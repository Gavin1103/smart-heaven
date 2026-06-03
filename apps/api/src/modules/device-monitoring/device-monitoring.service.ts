import { Injectable, Logger } from '@nestjs/common';
import { Cron, CronExpression } from '@nestjs/schedule';
import { ConfigService } from '@nestjs/config';
import { PrismaClient } from '@generated/prisma/client';

// A device is considered offline if no telemetry has arrived within this window.
const OFFLINE_THRESHOLD_MS = 90_000;

@Injectable()
export class DeviceMonitoringService {
    private readonly logger = new Logger(DeviceMonitoringService.name);
    private readonly prisma = new PrismaClient();

    constructor(private readonly config: ConfigService) {}

    @Cron(CronExpression.EVERY_MINUTE)
    async checkOfflineDevices(): Promise<void> {
        const now = new Date();
        const threshold = new Date(now.getTime() - OFFLINE_THRESHOLD_MS);

        const devices = await this.prisma.device.findMany({
            where: { lastSeenAt: { not: null } },
        });

        for (const device of devices) {
            const lastSeen = device.lastSeenAt as Date;
            const isOverdue = lastSeen < threshold;

            if (isOverdue && device.status !== 'OFFLINE') {
                // Transition ONLINE/MAINTENANCE/ERROR → OFFLINE
                await this.prisma.$transaction([
                    this.prisma.device.update({
                        where: { id: device.id },
                        data: { status: 'OFFLINE' },
                    }),
                    this.prisma.log.create({
                        data: {
                            deviceId: device.id,
                            level: 'WARNING',
                            eventType: 'DEVICE_OFFLINE',
                            message: `Device went offline. Last seen at ${lastSeen.toISOString()}.`,
                        },
                    }),
                ]);

                this.logger.warn(`Device ${device.code} marked OFFLINE (last seen ${lastSeen.toISOString()})`);
                await this.sendWebhookAlert(device.code, device.name, lastSeen);
            } else if (!isOverdue && device.status === 'OFFLINE') {
                // Transition OFFLINE → ONLINE (device recovered)
                await this.prisma.$transaction([
                    this.prisma.device.update({
                        where: { id: device.id },
                        data: { status: 'ONLINE' },
                    }),
                    this.prisma.log.create({
                        data: {
                            deviceId: device.id,
                            level: 'INFO',
                            eventType: 'DEVICE_RECOVERED',
                            message: `Device recovered. Last seen at ${lastSeen.toISOString()}.`,
                        },
                    }),
                ]);

                this.logger.log(`Device ${device.code} recovered — marked ONLINE`);
            }
        }
    }

    private async sendWebhookAlert(code: string, name: string, offlineSince: Date): Promise<void> {
        const url = this.config.get<string>('ALERT_WEBHOOK_URL');
        if (!url) {
            this.logger.warn(`Webhook skipped for ${code}: ALERT_WEBHOOK_URL is not set`);
            return;
        }

        this.logger.log(`Sending webhook for ${code} to ${url}`);
        try {
            const res = await fetch(url, {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ deviceCode: code, deviceName: name, offlineSince }),
            });
            this.logger.log(`Webhook delivered for ${code} — HTTP ${res.status}`);
        } catch (err) {
            // Webhook failure must never block the offline detection job.
            this.logger.warn(`Webhook delivery failed for device ${code}: ${(err as Error).message}`);
        }
    }
}

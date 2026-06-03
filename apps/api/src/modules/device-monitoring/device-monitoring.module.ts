import { Module } from '@nestjs/common';
import { DeviceMonitoringService } from './device-monitoring.service';

@Module({
    providers: [DeviceMonitoringService],
})
export class DeviceMonitoringModule {}

import { Module } from '@nestjs/common';
import { APP_GUARD } from '@nestjs/core';
import { ConfigModule } from '@nestjs/config';
import { ThrottlerModule, ThrottlerGuard } from '@nestjs/throttler';
import { ScheduleModule } from '@nestjs/schedule';
import { AuthModule } from './modules/auth/auth.module';
import { UserModule } from './modules/user/user.module';
import { HealthModule } from './modules/health/health.module';
import { HardwareTypeModule } from './modules/hardware-type/hardware-type.module';
import { DeviceModule } from './modules/device/device.module';
import { LogModule } from './modules/log/log.module';
import { DeviceStateModule } from './modules/device-state/device-state.module';
import { TelemetryModule } from './modules/telemetry/telemetry.module';
import { DeviceMonitoringModule } from './modules/device-monitoring/device-monitoring.module';
import { JwtAuthGuard } from './modules/auth/guards/jwt-auth.guard';
import { RolesGuard } from './modules/auth/guards/roles.guard';

@Module({
  imports: [
    ConfigModule.forRoot({ isGlobal: true }),
    ThrottlerModule.forRoot([{ ttl: 60000, limit: 10 }]),
    ScheduleModule.forRoot(),
    AuthModule,
    TelemetryModule,
    LogModule,
    HardwareTypeModule,
    DeviceStateModule,
    DeviceModule,
    UserModule,
    HealthModule,
    DeviceMonitoringModule,
  ],
  providers: [
    { provide: APP_GUARD, useClass: ThrottlerGuard },
    { provide: APP_GUARD, useClass: JwtAuthGuard },
    { provide: APP_GUARD, useClass: RolesGuard },
  ],
})
export class AppModule {}


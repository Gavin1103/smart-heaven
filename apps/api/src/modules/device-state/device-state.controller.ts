import { Body, Controller, Get, Param, ParseIntPipe, Put } from '@nestjs/common';
import { DeviceStateService } from './device-state.service';
import {UpsertDeviceStateDto} from "./dto/upsert-device-state.dto";

@Controller('device-state')
export class DeviceStateController {
    constructor(private readonly deviceStateService: DeviceStateService) {}

    @Get('/:deviceId')
    getByDeviceId(@Param('deviceId', ParseIntPipe) deviceId: number) {
        return this.deviceStateService.getByDeviceId(deviceId);
    }

    @Put()
    upsertDeviceState(@Body() dto: UpsertDeviceStateDto) {
        return this.deviceStateService.upsertDeviceState(dto);
    }
}
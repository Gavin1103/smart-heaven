import {Controller, Get, Param, ParseIntPipe} from '@nestjs/common';
import {DeviceStateService} from './device-state.service';

@Controller('device-state')
export class DeviceStateController {
    constructor(private readonly deviceStateService: DeviceStateService) {
    }

    @Get('/:deviceId')
    getByDeviceId(@Param('deviceId', ParseIntPipe) deviceId: number) {
        return this.deviceStateService.getByDeviceId(deviceId);
    }
}
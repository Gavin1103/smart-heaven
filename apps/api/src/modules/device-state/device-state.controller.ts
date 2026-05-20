import {Body, Controller, Get, HttpCode, HttpStatus, Param, ParseIntPipe, Put} from '@nestjs/common';
import {ApiBody, ApiOperation, ApiTags} from '@nestjs/swagger';
import {DeviceStateService} from './device-state.service';
import {UpsertDeviceStateDto} from './dto/upsert-device-state.dto';

@ApiTags('device-state')
@Controller('device-state')
export class DeviceStateController {
    constructor(private readonly deviceStateService: DeviceStateService) {
    }

    @Get('/:deviceId')
    @ApiOperation({summary: 'Get device state by device ID'})
    getByDeviceId(@Param('deviceId', ParseIntPipe) deviceId: number) {
        return this.deviceStateService.getByDeviceId(deviceId);
    }

    @Put('/:deviceId')
    @HttpCode(HttpStatus.OK)
    @ApiOperation({summary: 'Create or update device state'})
    @ApiBody({type: UpsertDeviceStateDto})
    upsertDeviceState(
        @Param('deviceId', ParseIntPipe) deviceId: number,
        @Body() dto: Omit<UpsertDeviceStateDto, 'deviceId'>,
    ) {
        return this.deviceStateService.upsertDeviceState({...dto, deviceId});
    }
}

import {Body, Controller, Get, HttpCode, HttpStatus, Param, ParseIntPipe, Put, Query, UseGuards} from '@nestjs/common';
import {ApiBearerAuth, ApiBody, ApiHeader, ApiOperation, ApiSecurity, ApiTags} from '@nestjs/swagger';
import {DeviceStateService} from './device-state.service';
import {UpsertDeviceStateDto} from './dto/upsert-device-state.dto';
import {JwtAuthGuard} from '../auth/guards/jwt-auth.guard';
import {JwtOrApiKeyGuard} from '../auth/guards/jwt-or-api-key.guard';

@ApiTags('device-state')
@Controller('device-state')
@UseGuards(JwtAuthGuard)
@ApiBearerAuth()
export class DeviceStateController {
    constructor(private readonly deviceStateService: DeviceStateService) {
    }

    @Get()
    @ApiOperation({summary: 'Get device states for multiple device IDs'})
    getByDeviceIds(@Query('deviceIds') deviceIds: string) {
        const ids = (deviceIds ?? '').split(',').map(Number).filter(n => !isNaN(n) && n > 0);
        return this.deviceStateService.getByDeviceIds(ids);
    }

    @Get('/:deviceId')
    @ApiOperation({summary: 'Get device state by device ID'})
    getByDeviceId(@Param('deviceId', ParseIntPipe) deviceId: number) {
        return this.deviceStateService.getByDeviceId(deviceId);
    }

    @Put('/:deviceId')
    @HttpCode(HttpStatus.OK)
    @UseGuards(JwtOrApiKeyGuard)
    @ApiSecurity('X-Api-Key')
    @ApiOperation({summary: 'Create or update device state'})
    @ApiBody({type: UpsertDeviceStateDto})
    upsertDeviceState(
        @Param('deviceId', ParseIntPipe) deviceId: number,
        @Body() dto: Omit<UpsertDeviceStateDto, 'deviceId'>,
    ) {
        return this.deviceStateService.upsertDeviceState({...dto, deviceId});
    }
}

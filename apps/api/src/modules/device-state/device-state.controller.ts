import {Body, Controller, Get, HttpCode, HttpStatus, Param, ParseIntPipe, Put, UseGuards} from '@nestjs/common';
import {ApiBearerAuth, ApiBody, ApiOperation, ApiTags} from '@nestjs/swagger';
import {DeviceStateService} from './device-state.service';
import {UpsertDeviceStateDto} from './dto/upsert-device-state.dto';
import {JwtAuthGuard} from '../auth/guards/jwt-auth.guard';
import {RolesGuard} from '../auth/guards/roles.guard';
import {Roles} from '../auth/decorators/roles.decorator';
import {Role} from '@generated/prisma/enums';

@ApiTags('device-state')
@Controller('device-state')
@UseGuards(JwtAuthGuard)
@ApiBearerAuth()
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
    @UseGuards(RolesGuard)
    @Roles(Role.ADMIN)
    @ApiOperation({summary: 'Create or update device state'})
    @ApiBody({type: UpsertDeviceStateDto})
    upsertDeviceState(
        @Param('deviceId', ParseIntPipe) deviceId: number,
        @Body() dto: Omit<UpsertDeviceStateDto, 'deviceId'>,
    ) {
        return this.deviceStateService.upsertDeviceState({...dto, deviceId});
    }
}

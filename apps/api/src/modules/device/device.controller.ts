import {ApiBearerAuth, ApiBody, ApiOperation, ApiTags} from "@nestjs/swagger";
import {Body, Controller, Post, UseGuards} from "@nestjs/common";
import {DeviceService} from "./device.service";
import {JwtAuthGuard} from "../auth/guards/jwt-auth.guard";
import {RolesGuard} from "../auth/guards/roles.guard";
import {Roles} from "../auth/decorators/roles.decorator";
import {Role} from "@generated/prisma/enums";
import {CreateHardwareTypeDto} from "../hardware-type/dto/create-hardware-type";
import {ApiSuccessResponseDecorator} from "../../common/decorators/api-success-response.decorator";
import {HardwareTypeDto} from "../hardware-type/dto/hardware-type.dto";
import {ApiErrorResponsesDecorator} from "../../common/decorators/api-error-response.decorator";
import {CreateDeviceDto} from "./dto/create-device.dto";
import {DeviceDto} from "./dto/device.dto";

@ApiTags('device')
@Controller('device')
export class DeviceController {

    constructor(private readonly deviceService: DeviceService) {
    }

    @Post('/create-device')
    // @UseGuards(JwtAuthGuard, RolesGuard)
    // @Roles(Role.ADMIN)
    @ApiBearerAuth()
    @ApiOperation({summary: 'Create a device'})
    @ApiBody({type: CreateDeviceDto})
    @ApiSuccessResponseDecorator(
        undefined,
        204,
        'Successfully created telemetry',
    )
    @ApiErrorResponsesDecorator(401, 403, 404, 409, 400)
    async createHardwareType(@Body() dto: CreateDeviceDto) {
        const data = await this.deviceService.createDevice(dto)

        return {
            message: 'Successfully created device',
            data: data
        }
    }
}
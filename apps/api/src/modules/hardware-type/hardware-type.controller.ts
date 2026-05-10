import {Body, Controller, Post, UseGuards} from "@nestjs/common";
import {ApiBearerAuth, ApiBody, ApiOperation, ApiTags} from "@nestjs/swagger";
import {HardwareTypeService} from "./hardware-type.service";
import {ApiSuccessResponseDecorator} from "../../common/decorators/api-success-response.decorator";
import {ApiErrorResponsesDecorator} from "../../common/decorators/api-error-response.decorator";
import {CreateHardwareTypeDto} from "./dto/create-hardware-type";
import {HardwareTypeDto} from "./dto/hardware-type.dto";
import {JwtAuthGuard} from "../auth/guards/jwt-auth.guard";
import {RolesGuard} from "../auth/guards/roles.guard";
import {Roles} from "../auth/decorators/roles.decorator";
import {Role} from "@generated/prisma/enums";

@ApiTags('hardwareType')
@Controller('hardware-type')
export class HardwareTypeController {
    constructor(private readonly hardwareTypeService: HardwareTypeService) {
    }

    @Post('/create-hardware-type')
    @UseGuards(JwtAuthGuard, RolesGuard)
    @Roles(Role.ADMIN)
    @ApiBearerAuth()
    @ApiOperation({summary: 'Create a hardware type'})
    @ApiBody({type: CreateHardwareTypeDto})
    @ApiSuccessResponseDecorator(
        HardwareTypeDto,
        201,
        'Successfully created hardware type',
    )
    @ApiErrorResponsesDecorator(401, 403, 404, 409, 400)
    async createHardwareType(@Body() dto: CreateHardwareTypeDto) {
        const data = await this.hardwareTypeService.createHardwareType(dto)

        return {
            message: 'Successfully created hardware type',
            data: data
        }
    }
}

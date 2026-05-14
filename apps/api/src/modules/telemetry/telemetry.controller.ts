import {Body, Controller, HttpCode, HttpStatus, Post} from '@nestjs/common';
import {ApiBody, ApiOperation, ApiTags} from '@nestjs/swagger';
import {TelemetryService} from './telemetry.service';
import {CreateTelemetryDto} from "./dto/create-telemetry.dto";
import {ApiErrorResponsesDecorator} from "../../common/decorators/api-error-response.decorator";
import {ApiSuccessResponseDecorator} from "../../common/decorators/api-success-response.decorator";
import {ApiResponseDto} from "../../common/dto/api-response.dto";

@ApiTags('Telemetry')
@Controller('api/v1/telemetry')
export class TelemetryController {
    constructor(private readonly telemetryService: TelemetryService) {
    }

    @Post()
    @HttpCode(HttpStatus.NO_CONTENT)
    // @UseGuards(JwtAuthGuard, RolesGuard)
    // @Roles(Role.ADMIN)
    // @ApiBearerAuth()
    @ApiOperation({summary: 'Receive telemetry from embedded devices'})
    @ApiBody({type: CreateTelemetryDto})
    @ApiSuccessResponseDecorator(
        ApiResponseDto,
        204,
        "Successfully created telemetry"
    )
    @ApiErrorResponsesDecorator(401, 403, 404, 400)
    async receiveTelemetry(@Body() dto: CreateTelemetryDto) {
        await this.telemetryService.receiveTelemetry(dto);
    }
}
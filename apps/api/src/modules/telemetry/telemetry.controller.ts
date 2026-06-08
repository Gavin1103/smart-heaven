import {Body, Controller, HttpCode, HttpStatus, Post, UseGuards} from '@nestjs/common';
import {ApiBearerAuth, ApiBody, ApiHeader, ApiOperation, ApiSecurity, ApiTags} from '@nestjs/swagger';
import {TelemetryService} from './telemetry.service';
import {CreateTelemetryDto} from "./dto/create-telemetry.dto";
import {ApiErrorResponsesDecorator} from "../../common/decorators/api-error-response.decorator";
import {ApiSuccessResponseDecorator} from "../../common/decorators/api-success-response.decorator";
import {ApiResponseDto} from "../../common/dto/api-response.dto";
import {JwtOrApiKeyGuard} from "../auth/guards/jwt-or-api-key.guard";
import {Throttle} from "@nestjs/throttler";

@ApiTags('Telemetry')
@Controller('telemetry')
@UseGuards(JwtOrApiKeyGuard)
@ApiBearerAuth()
@ApiSecurity('X-Api-Key')
export class TelemetryController {
    constructor(private readonly telemetryService: TelemetryService) {
    }

    @Post()
    @HttpCode(HttpStatus.NO_CONTENT)
    @ApiOperation({summary: 'Receive telemetry from embedded devices'})
    @ApiBody({type: CreateTelemetryDto})
    @ApiSuccessResponseDecorator(ApiResponseDto, 204, "Successfully created telemetry")
    @ApiErrorResponsesDecorator(401, 404, 400)
    @Throttle({ default: { limit: 60, ttl: 60000 } })
    async receiveTelemetry(@Body() dto: CreateTelemetryDto) {
        await this.telemetryService.receiveTelemetry(dto);
    }
}

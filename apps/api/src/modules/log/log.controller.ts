import {Body, Controller, Get, Post, Query, UseGuards} from '@nestjs/common';
import {LogService} from './log.service';
import {CreateLogDto} from './dto/create-log.dto';
import {JwtAuthGuard} from "../auth/guards/jwt-auth.guard";
import {RolesGuard} from "../auth/guards/roles.guard";
import {Roles} from "../auth/decorators/roles.decorator";
import {Role} from "@generated/prisma/enums";
import {ApiBearerAuth, ApiBody, ApiOperation, ApiQuery} from "@nestjs/swagger";
import {CreateHardwareTypeDto} from "../hardware-type/dto/create-hardware-type";
import {ApiSuccessResponseDecorator} from "../../common/decorators/api-success-response.decorator";
import {HardwareTypeDto} from "../hardware-type/dto/hardware-type.dto";
import {ApiErrorResponsesDecorator} from "../../common/decorators/api-error-response.decorator";
import {LogDto} from "./dto/log.dto";

@Controller('logs')
export class LogController {
    constructor(private readonly logService: LogService) {
    }

    @Post('/create-log')
    // @UseGuards(JwtAuthGuard, RolesGuard)
    // @Roles(Role.ADMIN)
    @ApiBearerAuth()
    @ApiOperation({summary: 'Create a log for a device'})
    @ApiBody({type: CreateLogDto})
    @ApiSuccessResponseDecorator(
        LogDto,
        201,
        'Successfully created hardware type',
    )
    @ApiErrorResponsesDecorator(401, 403, 404, 409, 400)
    async createLog(@Body() dto: CreateLogDto) {
        const data = await this.logService.createLog(dto)

        return {
            message: 'Successfully created log',
            data: data
        }
    }

    @Get()
    @ApiOperation({
        summary: 'Fetch paginated logs',
    })
    @ApiQuery({
        name: 'page',
        required: false,
        example: 1,
        description: 'Page number',
    })
    @ApiQuery({
        name: 'limit',
        required: false,
        example: 25,
        description: 'Amount of logs per page',
    })
    @ApiQuery({
        name: 'deviceId',
        required: false,
        example: 1,
        description: 'Filter logs by device id',
    })
    findMany(
        @Query('page') page?: string,
        @Query('limit') limit?: string,
        @Query('deviceId') deviceId?: string,
    ) {
        return this.logService.findMany(
            page ? parseInt(page) : 1,
            limit ? parseInt(limit) : 25,
            deviceId ? parseInt(deviceId) : undefined,
        );
    }
}
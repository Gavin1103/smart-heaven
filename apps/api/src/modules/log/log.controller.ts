import {Body, Controller, Get, Post, Query} from '@nestjs/common';
import {ApiBody, ApiOperation, ApiQuery, ApiTags} from "@nestjs/swagger";
import {LogService} from './log.service';
import {CreateLogDto} from './dto/create-log.dto';
import {LogDto} from "./dto/log.dto";
import {ApiSuccessResponseDecorator} from "../../common/decorators/api-success-response.decorator";
import {ApiErrorResponsesDecorator} from "../../common/decorators/api-error-response.decorator";

@ApiTags('logs')
@Controller('logs')
export class LogController {
    constructor(private readonly logService: LogService) {
    }

    @Post()
    @ApiOperation({summary: 'Create a log entry'})
    @ApiBody({type: CreateLogDto})
    @ApiSuccessResponseDecorator(LogDto, 201, 'Log created successfully')
    @ApiErrorResponsesDecorator(404, 400)
    async createLog(@Body() dto: CreateLogDto) {
        const data = await this.logService.createLog(dto);
        return {message: 'Log created successfully', data};
    }

    @Get()
    @ApiOperation({summary: 'Fetch paginated logs'})
    @ApiQuery({name: 'page', required: false, example: 1, description: 'Page number'})
    @ApiQuery({name: 'limit', required: false, example: 25, description: 'Amount of logs per page'})
    @ApiQuery({name: 'deviceId', required: false, example: 1, description: 'Filter logs by device id'})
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
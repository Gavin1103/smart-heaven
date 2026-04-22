import { ApiProperty } from '@nestjs/swagger';
import { ApiResponse } from '@sm/shared-types';

export class ApiResponseDto<T> implements ApiResponse<T> {
  @ApiProperty({ example: '2026-03-13T12:00:00.000Z' })
  timestamp: string;

  @ApiProperty({ example: 201 })
  status: number;

  @ApiProperty({ example: true })
  success: true;

  @ApiProperty({ example: 'User successfully created' })
  message: string;

  data: T;
}

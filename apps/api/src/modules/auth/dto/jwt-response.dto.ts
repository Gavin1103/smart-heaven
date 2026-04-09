import { JwtResponse } from '@sm/shared-types';
import { ApiProperty } from '@nestjs/swagger';

export class JwtResponseDto implements JwtResponse {
  @ApiProperty()
  token: string;
}

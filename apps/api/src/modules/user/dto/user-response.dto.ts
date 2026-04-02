import { ApiProperty } from '@nestjs/swagger';
import { UserResponse } from '@sm/shared-types';

export class UserResponseDto implements UserResponse {
  @ApiProperty()
  id: number;

  @ApiProperty()
  email: string;

  @ApiProperty()
  firstName: string;

  @ApiProperty()
  lastName: string;
}

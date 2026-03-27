import {
  ConflictException,
  Injectable,
  NotFoundException,
} from '@nestjs/common';
import { CreateUserRequestDto } from './dto/create-user-request.dto';
import { UserRepository } from './user.repository';
import { User } from '@generated/prisma/client';
import { UserResponse } from '@sm/shared-types';

@Injectable()
export class UserService {
  constructor(private readonly userRepository: UserRepository) {}

  async me(userEmail: string): Promise<UserResponse> {
    const user = await this.userRepository.findByEmail(userEmail);

    if (!user) {
      throw new NotFoundException('User not found');
    }
    return this.toUserResponse(user);
  }

  async createUser(createUserDto: CreateUserRequestDto): Promise<UserResponse> {
    const existingUser: User | null = await this.userRepository.findByEmail(
      createUserDto.email,
    );
    if (existingUser) {
      throw new ConflictException('Email already in use');
    }
    // const hashedPassword = await hash(createUserDto.password, 10);
    const createdUser: User = await this.userRepository.createUser({
      email: createUserDto.email,
      firstName: createUserDto.firstName,
      lastName: createUserDto.lastName,
      password: createUserDto.password,
    });

    return this.toUserResponse(createdUser);
  }

  private toUserResponse(user: User): UserResponse {
    return {
      id: user.id,
      email: user.email,
      firstName: user.firstName,
      lastName: user.lastName,
    } satisfies UserResponse;
  }
}

import {
    ConflictException,
    Injectable,
    NotFoundException,
} from '@nestjs/common';
import {CreateUserRequestDto} from './dto/create-user-request.dto';
import {UserRepository} from './user.repository';
import {User} from '@generated/prisma/client';
import {UserResponseDto} from "./dto/user-response.dto";
import * as bcrypt from 'bcrypt';

@Injectable()
export class UserService {
    constructor(private readonly userRepository: UserRepository) {
    }

    async me(userEmail: string): Promise<UserResponseDto> {
        const user = await this.userRepository.findByEmail(userEmail);

        if (!user) {
            throw new NotFoundException('User not found');
        }
        return this.toUserResponse(user);
    }

    async createUser(createUserDto: CreateUserRequestDto): Promise<UserResponseDto> {
        const existingUser: User | null = await this.userRepository.findByEmail(
            createUserDto.email,
        );
        if (existingUser) {
            throw new ConflictException('Email already in use');
        }
        const hashedPassword = await bcrypt.hash(createUserDto.password, 10);
        const createdUser: User = await this.userRepository.createUser({
            email: createUserDto.email,
            firstName: createUserDto.firstName,
            lastName: createUserDto.lastName,
            password: hashedPassword,
        });

        return this.toUserResponse(createdUser);
    }

    private toUserResponse(user: User): UserResponseDto {
        return {
            id: user.id,
            email: user.email,
            firstName: user.firstName,
            lastName: user.lastName,
        } satisfies UserResponseDto;
    }
}

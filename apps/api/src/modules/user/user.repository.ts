import { Injectable } from '@nestjs/common';
import { PrismaClient, Role, User } from '@generated/prisma/client';
import { CreateUserRequestDto } from './dto/create-user-request.dto';

@Injectable()
export class UserRepository {
  prisma = new PrismaClient();

  findByEmail(email: string): Promise<User | null> {
    return this.prisma.user.findUnique({
      where: { email },
    });
  }

  createUser(data: CreateUserRequestDto): Promise<User> {
    return this.prisma.user.create({
      data: {
        email: data.email,
        password: data.password,
        firstName: data.firstName,
        lastName: data.lastName,
        role: Role.USER,
      },
    });
  }
}

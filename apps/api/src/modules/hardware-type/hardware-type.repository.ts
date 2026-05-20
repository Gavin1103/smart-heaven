import {Injectable} from "@nestjs/common";
import {HardwareType, PrismaClient} from '@generated/prisma/client';
import {CreateHardwareTypeDto} from "./dto/create-hardware-type";

@Injectable()
export class HardwareTypeRepository {
    private readonly prisma = new PrismaClient();

    public async createHardwareType(dto: CreateHardwareTypeDto) {
        return this.prisma.hardwareType.create({
            data: dto
        })
    }

    public async findByKey(key: string): Promise<HardwareType | null> {
        return this.prisma.hardwareType.findUnique({
            where: {
                key: key
            }
        })
    }

    public async doesKeyExist(key: string): Promise<boolean> {
        return (
            (await this.prisma.hardwareType.findUnique({
                where: { key },
            })) !== null
        );
    }
}
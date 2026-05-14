import {PrismaClient} from "@generated/prisma/client";
import {CreateDeviceDto} from "./dto/create-device.dto";

export class DeviceRepository {
    private readonly prisma = new PrismaClient();

    public async createDevice(dto: CreateDeviceDto, hardwareTypeId: number) {
        return this.prisma.device.create({
            data: {
                name: dto.name,
                code: dto.code,
                description: dto.description,
                locationName: dto.locationName,
                hardwareType: {
                    connect: {
                        id: hardwareTypeId,
                    },
                },
            },
        });
    }

    public async findDeviceByCode(code: string) {
        return this.prisma.device.findUnique({
            where: {
                code: code,
            },
        });
    }

    public async findById(id: number) {
        return this.prisma.device.findUnique({
            where: {
                id: id,
            },
        });
    }

    public async doesCodeAlreadyExist(code: string) {
        return (await this.prisma.device.findUnique({
            where: {
                code: code,
            },
        })) !== null;
    }
}
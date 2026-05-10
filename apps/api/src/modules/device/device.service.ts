import {DeviceRepository} from "./device.repository";
import {CreateDeviceDto} from "./dto/create-device.dto";
import {HardwareTypeRepository} from "../hardware-type/hardware-type.repository";
import {ConflictException, Injectable, NotFoundException} from "@nestjs/common";
import {HardwareType} from "@generated/prisma/client";

@Injectable()
export class DeviceService {
    constructor(
        private readonly deviceRepository: DeviceRepository,
        private readonly hardwareTypeRepository: HardwareTypeRepository
    ) {
    }

    async createDevice(dto: CreateDeviceDto) {
        const hardwareType: HardwareType | null = await this.hardwareTypeRepository.findByKey(dto.hardwareTypeKey);

        if (!hardwareType) {
            throw new NotFoundException(`Hardware type with key: ${dto.hardwareTypeKey} does not exist`);
        }

        const doesCodeExist = await this.deviceRepository.doesCodeAlreadyExist(dto.code);

        if (doesCodeExist) {
            throw new ConflictException(`Device with code: ${dto.code} already exists`);
        }

        return this.deviceRepository.createDevice(dto, hardwareType.id)
    }
}
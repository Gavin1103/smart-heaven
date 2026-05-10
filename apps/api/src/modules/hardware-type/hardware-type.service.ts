import {ConflictException, Injectable} from "@nestjs/common";
import {HardwareTypeRepository} from "./hardware-type.repository";
import {CreateHardwareTypeDto} from "./dto/create-hardware-type";

@Injectable()
export class HardwareTypeService {
    constructor(private readonly hardwareTypeRepository: HardwareTypeRepository) {
    }

    async createHardwareType(dto: CreateHardwareTypeDto) {

        const doesKeyExist = await this.hardwareTypeRepository.doesKeyExist(dto.key);

        if (doesKeyExist) {
            throw new ConflictException(`Key: ${dto.key} already exists`);
        }

        return await this.hardwareTypeRepository.createHardwareType(dto);
    }

}
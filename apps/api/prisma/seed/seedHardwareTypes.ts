import {HardwareTypeKey} from "@generated/prisma/enums";
import {PrismaClient} from "@generated/prisma/client";

const prisma = new PrismaClient();

export async function seedHardwareTypes() {
    console.log('🌱 Seeding hardware types...');

    const types = [
        {key: HardwareTypeKey.RAILWAY_BARRIER, name: 'Railway Barrier'},
        {key: HardwareTypeKey.TRAFFIC_LIGHT, name: 'Traffic Light'},
        {key: HardwareTypeKey.PARKING_SPOT, name: 'Parking Spot'},
    ];

    for (const type of types) {
        await prisma.hardwareType.upsert({
            where: {key: type.key},
            update: {},
            create: type,
        });
    }

    console.log('✅ Hardware types seeded');
}
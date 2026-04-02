import {PrismaClient, DeviceStatus, HardwareTypeKey} from '@generated/prisma/client';

const prisma = new PrismaClient();

export async function seedDevices() {
    console.log('🌱 Seeding devices...');

    const trafficLightType = await prisma.hardwareType.findUnique({
        where: {key: HardwareTypeKey.TRAFFIC_LIGHT},
    });

    const railwayType = await prisma.hardwareType.findUnique({
        where: {key: HardwareTypeKey.RAILWAY_BARRIER},
    });

    const parkingType = await prisma.hardwareType.findUnique({
        where: {key: HardwareTypeKey.PARKING_SPOT},
    });

    if (!trafficLightType || !railwayType || !parkingType) {
        throw new Error('Hardware types must be seeded first');
    }

    const devices = [
        // 🚦 Traffic lights
        {name: 'Traffic Light A', code: 'TL-01', hardwareTypeId: trafficLightType.id},
        {name: 'Traffic Light B', code: 'TL-02', hardwareTypeId: trafficLightType.id},
        {name: 'Traffic Light C', code: 'TL-03', hardwareTypeId: trafficLightType.id},

        // 🚧 Railway barrier
        {name: 'Railway Barrier A', code: 'RB-01', hardwareTypeId: railwayType.id},

        // 🅿️ Parking spots
        {name: 'Parking Spot 1', code: 'PS-01', hardwareTypeId: parkingType.id},
        {name: 'Parking Spot 2', code: 'PS-02', hardwareTypeId: parkingType.id},
    ];

    for (const device of devices) {
        await prisma.device.upsert({
            where: {code: device.code},
            update: {},
            create: {
                ...device,
                status: DeviceStatus.ONLINE,
            },
        });
    }

    console.log('✅ Devices seeded');
}
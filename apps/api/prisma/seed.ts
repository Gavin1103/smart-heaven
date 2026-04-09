import {PrismaClient} from '@generated/prisma/client';
import {seedUsers} from "./seed/seedUsers";
import {seedLogs} from "./seed/seedLogs";
import {seedHardwareTypes} from "./seed/seedHardwareTypes";
import {seedDevices} from "./seed/seedDevices";
import {seedDeviceStates} from "./seed/seedDeviceStates";

const prisma = new PrismaClient();

async function main() {
    await seedLogs();
    await seedHardwareTypes();
    await seedDevices();
    await seedDeviceStates();
    await seedLogs();
}

main()
    .catch((e) => {
        console.error(e);
        process.exit(1);
    })
    .finally(async () => {
        await prisma.$disconnect();
    });

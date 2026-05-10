import {Module} from '@nestjs/common';
import {UserModule} from './modules/user/user.module';
import {HealthModule} from './modules/health/health.module';
import {AuthModule} from './modules/auth/auth.module';
import {ConfigModule} from "@nestjs/config";

@Module({
    imports: [
        AuthModule,
        UserModule,
        HealthModule,
        ConfigModule.forRoot({
            isGlobal: true,
        }),],
})
export class AppModule {
}

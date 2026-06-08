import {NestFactory} from '@nestjs/core';
import {AppModule} from './app.module';
import {SwaggerModule, DocumentBuilder} from '@nestjs/swagger';
import {ValidationPipe} from '@nestjs/common';
import {ResponseInterceptor} from './common/interceptors/response.interceptor';
import {HttpExceptionFilter} from './common/filters/http-exception.filter';
import helmet from 'helmet';


async function bootstrap() {
    const app = await NestFactory.create(AppModule);

    app.use(helmet());
    app.getHttpAdapter().getInstance().set('trust proxy', 1);

    app.enableCors({
        origin: process.env.NODE_ENV === 'production'
            ? 'https://smart-heaven-web.gavintjin.nl'
            : 'http://localhost:5173',
        credentials: true,
    });

    // if (process.env.NODE_ENV !== 'production') {
    const config = new DocumentBuilder()
        .setTitle('Smart Heaven API')
        .setDescription('SCCN API description')
        .setVersion('1.0')
        .addTag('SCCN')
        .addBearerAuth()
        .addApiKey({type: 'apiKey', name: 'X-Api-Key', in: 'header'}, 'X-Api-Key')
        .build();
    SwaggerModule.setup('/docs', app, () => SwaggerModule.createDocument(app, config));
    // }

    app.useGlobalPipes(
        new ValidationPipe({
            whitelist: true,
            forbidNonWhitelisted: true,
            transform: true,
        }),
    );

    app.useGlobalInterceptors(new ResponseInterceptor());
    app.useGlobalFilters(new HttpExceptionFilter());

    await app.listen(process.env.PORT ?? 3000);
}

void bootstrap();

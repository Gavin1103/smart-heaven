import { Test, TestingModule } from '@nestjs/testing';
import { INestApplication, ValidationPipe } from '@nestjs/common';
import request from 'supertest';
import { App } from 'supertest/types';
import { ThrottlerModule, ThrottlerGuard } from '@nestjs/throttler';
import { Reflector } from '@nestjs/core';
import { AuthController } from './auth.controller';
import { AuthService } from './auth.service';

const mockAuthService = {
  login: jest.fn().mockResolvedValue({ token: 'mock-jwt-token' }),
};

describe('AuthController – rate limiting', () => {
  let app: INestApplication<App>;

  beforeEach(async () => {
    mockAuthService.login.mockClear();

    const module: TestingModule = await Test.createTestingModule({
      imports: [
        ThrottlerModule.forRoot([{ ttl: 60000, limit: 10 }]),
      ],
      controllers: [AuthController],
      providers: [
        { provide: AuthService, useValue: mockAuthService },
        ThrottlerGuard,
        { provide: Reflector, useValue: new Reflector() },
      ],
    }).compile();

    app = module.createNestApplication();
    app.useGlobalGuards(module.get(ThrottlerGuard));
    app.useGlobalPipes(new ValidationPipe({ whitelist: true, transform: true }));
    await app.init();
  });

  afterEach(async () => {
    await app.close();
  });

  const validLoginBody = { email: 'user@example.com', password: 'password123' };

  it('allows up to 3 login attempts within the time window', async () => {
    for (let i = 0; i < 3; i++) {
      const res = await request(app.getHttpServer())
        .post('/auth/login')
        .send(validLoginBody);

      expect(res.status).not.toBe(429);
    }
  });

  it('returns 429 on the 4th login attempt within the time window', async () => {
    for (let i = 0; i < 3; i++) {
      await request(app.getHttpServer())
        .post('/auth/login')
        .send(validLoginBody);
    }

    const res = await request(app.getHttpServer())
      .post('/auth/login')
      .send(validLoginBody);

    expect(res.status).toBe(429);
  });

  it('sets X-RateLimit headers on allowed requests', async () => {
    const res = await request(app.getHttpServer())
      .post('/auth/login')
      .send(validLoginBody);

    expect(res.status).not.toBe(429);
    expect(res.headers['x-ratelimit-limit']).toBe('3');
    expect(res.headers['x-ratelimit-remaining']).toBeDefined();
  });

  it('sets Retry-After header on a 429 response', async () => {
    for (let i = 0; i < 3; i++) {
      await request(app.getHttpServer())
        .post('/auth/login')
        .send(validLoginBody);
    }

    const res = await request(app.getHttpServer())
      .post('/auth/login')
      .send(validLoginBody);

    expect(res.status).toBe(429);
    expect(res.headers['retry-after']).toBeDefined();
  });
});

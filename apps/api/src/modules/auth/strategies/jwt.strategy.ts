import { Injectable } from '@nestjs/common';
import { PassportStrategy } from '@nestjs/passport';
import { ExtractJwt, Strategy } from 'passport-jwt';

/**
 * Represents the data stored inside the JWT payload.
 *
 * This payload is attached to the request as `req.user`
 * after the token has been successfully validated.
 */
export interface JwtPayload {
  sub: string;
  email: string;
  role: string;
}

/**
 * JWT strategy used by Passport to validate incoming bearer tokens.
 *
 * This strategy:
 * - extracts the JWT from the `Authorization` header
 * - verifies the token signature using the configured secret
 * - checks whether the token has expired
 * - attaches the validated payload to `req.user`
 */
@Injectable()
export class JwtStrategy extends PassportStrategy(Strategy) {
  constructor() {
    const jwtSecret = process.env.JWT_SECRET;

    /**
     * Fail fast when the JWT secret is missing.
     * The application should not start without a valid secret,
     * because token signing and verification would be insecure or impossible.
     */
    if (!jwtSecret) {
      throw new Error('JWT_SECRET is not defined');
    }

    super({
      /**
       * Extract the JWT from the Authorization header as a Bearer token.
       *
       * Example:
       * Authorization: Bearer <token>
       */
      jwtFromRequest: ExtractJwt.fromAuthHeaderAsBearerToken(),

      /**
       * Reject expired tokens automatically.
       */
      ignoreExpiration: false,

      /**
       * Secret key used to verify the JWT signature.
       */
      secretOrKey: jwtSecret,
    });
  }

  /**
   * Validates the decoded JWT payload.
   *
   * Whatever is returned here will be attached to `req.user`.
   * In this case, the full payload is returned as-is.
   *
   * @param payload The decoded JWT payload
   * @returns The validated payload
   */
  validate(payload: JwtPayload) {
    return payload;
  }
}

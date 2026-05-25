export const PrismaClient = jest.fn().mockImplementation(() => ({}));
export const Role = { ADMIN: 'ADMIN', USER: 'USER' };
export type User = {
  id: string;
  email: string;
  password: string;
  role: string;
};

-- AlterTable
ALTER TABLE "devices" ALTER COLUMN "status" SET DEFAULT 'OFFLINE';

-- Backfill: devices that were created with the old ONLINE default but have never reported
-- are marked OFFLINE so the dashboard shows the correct state for existing data.
UPDATE "devices" SET "status" = 'OFFLINE' WHERE "lastSeenAt" IS NULL;

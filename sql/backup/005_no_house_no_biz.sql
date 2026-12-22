-- "no house" / "no business" is now -1 (0 is a valid index of the first house / business).
-- Apply once to a database that was created by 001_accounts.sql before this change.
ALTER TABLE `accounts` ALTER COLUMN `House` SET DEFAULT -1;
ALTER TABLE `accounts` ALTER COLUMN `Bizz` SET DEFAULT -1;
UPDATE `accounts` SET `House` = -1 WHERE `House` = 999;
UPDATE `accounts` SET `Bizz` = -1 WHERE `Bizz` = 999;

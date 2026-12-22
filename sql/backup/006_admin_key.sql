-- Personal admin password (bcrypt hash). Empty = the admin sets it at the first /alogin.
-- Apply once to a database created by 001_accounts.sql before this change.
ALTER TABLE `accounts` ADD COLUMN `AdminKey` varchar(64) NOT NULL DEFAULT '' AFTER `Keyip`;

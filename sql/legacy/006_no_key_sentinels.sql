-- RLS: "nothing" markers in accounts change from 255 to -1. Run manually, once, with the server stopped, BEFORE starting the new gamemode build.
-- Reason: 255 is a valid house index (the server has 690 houses) and a valid player id (up to 1000 players).
-- Back up the `accounts` table first.

ALTER TABLE `accounts`
  MODIFY `pHouseKey` INT NOT NULL DEFAULT -1,
  MODIFY `pBusinessKey` INT NOT NULL DEFAULT -1,
  MODIFY `pWorkshopKey` INT NOT NULL DEFAULT -1,
  MODIFY `pLocal` INT NOT NULL DEFAULT -1;

UPDATE `accounts` SET `pBusinessKey` = -1 WHERE `pBusinessKey` = 255;
UPDATE `accounts` SET `pWorkshopKey` = -1 WHERE `pWorkshopKey` = 255;
UPDATE `accounts` SET `pLocal` = -1 WHERE `pLocal` = 255;

-- House 255 is a real house: keep 255 only for the account that really owns it.
UPDATE `accounts` a
LEFT JOIN `houses` h ON h.`id` = 255 AND h.`hOwned` = 1 AND h.`hOwner` = a.`name`
SET a.`pHouseKey` = -1
WHERE a.`pHouseKey` = 255 AND h.`id` IS NULL;

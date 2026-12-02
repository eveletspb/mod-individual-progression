START TRANSACTION;

DELETE FROM `creature_template_locale` WHERE `entry` = 351020 AND `locale` = 'ruRU';
INSERT INTO `creature_template_locale` (`entry`, `locale`, `Name`, `Title`, `VerifiedBuild`) VALUES
(351020, 'ruRU', 'Лотхиб', '', 0);

COMMIT;

INSERT IGNORE INTO items VALUES (1,'Red tonic',10,45,'potion'),(2,'Moon dew',12,40,'mana'),(3,'Willow bow',60,9,'weapon'),(4,'Moss cloak',48,4,'armor'),(5,'Forest amber',6,0,'material'),(6,'Starfall bow',180,22,'weapon');
INSERT IGNORE INTO quests VALUES (1,'Protect the village',0,5,100,50),(2,'Goblin watch',1,3,90,45),(3,'Howling woods',2,2,120,60),(4,'Clear the trail',-1,6,130,55),(5,'Amber patrol',-1,12,250,120);
INSERT IGNORE INTO items VALUES (7,'Sun helm',38,2,'head'),(8,'Iron greaves',45,3,'legs'),(9,'Wind boots',40,20,'boots'),(10,'Ward shield',80,5,'offhand'),(11,'Ruby ring',100,6,'ring'),(12,'Moon charm',120,8,'necklace'),(13,'Dawn blade',65,10,'weapon'),(14,'Ash staff',62,10,'weapon'),(15,'Twin fang',65,10,'weapon');
INSERT IGNORE INTO monsters VALUES (0,'Slime',32,8,7,24,54),(1,'Goblin',54,13,11,38,82),(2,'Wolf',75,16,16,55,112),(3,'Skeleton',92,17,20,60,78),(4,'Orc',145,21,30,85,67),(5,'Dark Knight',210,25,42,130,98),(6,'Dragon',520,28,180,460,74);
INSERT IGNORE INTO regions(id,name) VALUES (0,'Starter Village'),(1,'Green Forest'),(2,'Ancient Cave'),(3,'Forgotten Dungeon'),(4,'Dark Castle'),(5,'Dragon Temple');
INSERT IGNORE INTO offers(item) SELECT id FROM items WHERE kind<>'material';
INSERT IGNORE INTO profiles(hero) SELECT id FROM heroes;

INSERT IGNORE INTO monsters VALUES (7,'Training Dummy',1,0,0,0,0),(8,'Moonfang',175,14,40,95,92),(9,'Stone Eye',245,18,62,125,68),(10,'Gaoler',320,21,95,185,77),(11,'Ash Regent',420,25,130,245,87);
UPDATE monsters SET name='Training Dummy',hp=1,damage=0,gold=0,xp=0,speed=0 WHERE id=7 AND name='Briar King';

INSERT IGNORE INTO monsters VALUES (12,'Mire Witch',53,10,10,35,84),(13,'Frost Wisp',84,14,15,56,103),(14,'Veil Reaper',106,17,22,70,106),(15,'Cinder Imp',121,19,25,81,110),(16,'Brass Warden',182,21,37,102,73);

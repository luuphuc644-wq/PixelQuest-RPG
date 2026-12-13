-- Connect as pq_report on 127.0.0.1 port 33493. These reports only read game tables.
USE pixelquest_db;
SELECT VERSION() AS engine, CURRENT_USER() AS reader;
SELECT h.name,p.role_name,h.lvl,h.xp,h.gold,r.name AS region,h.x,h.y,h.version,p.victory
FROM heroes h INNER JOIN profiles p ON h.id=p.hero JOIN regions r ON r.id=h.zone ORDER BY h.lvl DESC,h.id;
SELECT h.name,b.slot,i.name AS item_name,b.qty,IF(b.slot<40,'Bag','Equipment') AS location
FROM heroes h JOIN bag b ON b.hero=h.id JOIN items i ON b.item=i.id ORDER BY h.name,b.slot;
SELECT h.name,q.name AS quest,p.kills,q.goal,IF(p.claimed,'CLAIMED',IF(p.kills>=q.goal,'COMPLETED','IN_PROGRESS')) AS status
FROM progress p JOIN heroes h ON h.id=p.hero JOIN quests q ON q.id=p.quest;
SELECT role_name,COUNT(*) AS heroes,ROUND(AVG(lvl),1) AS avg_level FROM profiles JOIN heroes ON id=hero GROUP BY role_name;
SELECT action,COUNT(*) AS events FROM history GROUP BY action;

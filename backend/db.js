const mysql = require('mysql2/promise'),
  fs = require('node:fs'),
  path = require('node:path')
const e = process.env
if (!e.DB_PASSWORD || !e.DB_NAME || !(e.JWT_ACCESS_SECRET?.length >= 32))
  throw Error('Check environment')
const pool = mysql.createPool({
  serverPublicKey: e.DB_PUBLIC_KEY
    ? fs.readFileSync(e.DB_PUBLIC_KEY)
    : undefined,
  host: e.DB_HOST,
  port: +e.DB_PORT || 3306,
  user: e.DB_USER,
  password: e.DB_PASSWORD,
  database: e.DB_NAME,
  connectionLimit: 8,
})
async function transaction(fn) {
  const c = await pool.getConnection()
  try {
    await c.beginTransaction()
    const result = await fn(
      async (sql, args = []) => (await c.execute(sql, args))[0],
    )
    await c.commit()
    return result
  } catch (err) {
    await c.rollback()
    throw err
  } finally {
    c.release()
  }
}
async function migrate() {
  for (const file of ['schema', 'seed']) {
    const sql = fs.readFileSync(
      path.join(__dirname, '../database', file + '.sql'),
      'utf8',
    )
    for (const statement of sql.split(';').filter((s) => s.trim()))
      await pool.query(statement)
  }
  await transaction(async q => {
    for (const { id, name, price, bonus, kind } of require('./loot').gear.values()) {
      await q('INSERT IGNORE INTO items(id,name,price,bonus,kind) VALUES(?,?,?,?,?)',
        [id, name, price, bonus, kind])
      const [row] = await q('SELECT kind FROM items WHERE id=?', [id])
      if (row?.kind !== kind) throw Error('Loot catalog conflict for item ' + id)
      await q('INSERT IGNORE INTO offers(item,available) VALUES(?,0)', [id])
    }
  })
}
module.exports = { pool, transaction, migrate }

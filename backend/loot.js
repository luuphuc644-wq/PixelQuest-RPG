// Fixed item IDs keep saved equipment stable across restarts.
const gear = new Map()
const sets = ['Briar', 'Moon', 'Crystal', 'Dusk', 'Ember', 'Dragon']
for (const [index, name] of sets.entries()) {
  const tier = index + 1
  for (const kind of ['weapon', 'armor']) {
    const weapon = kind === 'weapon'
    const id = 50001 + index * 2 + (weapon ? 0 : 1)
    gear.set(id, {
      id, tier, kind, name: name + (weapon ? ' Blade' : ' Mail'),
      price: 35 + tier * 25, bonus: weapon ? 6 + 5 * tier : 2 + 2 * tier,
    })
  }
}

function rollDrop(zone, boss, roll = Math.random()) {
  if (!boss && roll >= 0.2) return 5
  const tier = boss ? zone + 1 : Math.max(1, zone)
  return 50001 + (tier - 1) * 2 + (roll < (boss ? 0.5 : 0.1) ? 0 : 1)
}

module.exports = { gear, rollDrop }

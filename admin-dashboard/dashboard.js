const language = fetch('/vi.json').then(r => r.json())
let dictionary = {}
function vi(value) {
  return Object.hasOwn(dictionary, value) ? dictionary[value] : value
}
function catalogName(key, name) {
  return key === 'monsters' ? name : vi(name)
}
function historyDetail(a) {
  if (['buy', 'sell'].includes(a.action))
    return a.detail.replace(/^(\S+ )(.+)( x\d+)$/, (_, hero, item, count) => hero + vi(item) + count)
  return a.detail.replace(/^\w+(?= #)/, vi)
}
const el = (id) => document.getElementById(id)
let token = '',
  page = 1,
  chart,
  days,
  dataset
async function api(path, body, method = body ? 'POST' : 'GET') {
  dictionary = await language
  const r = await fetch('/api/v1/' + path, {
    method,
    headers: {
      Authorization: 'Bearer ' + token,
      'Content-Type': 'application/json',
    },
    body: JSON.stringify(body),
  })
  const j = await r.json()
  if (r.status === 401) reset()
  if (!r.ok) throw Error(vi(j.error.message))
  return j.data
}
function reset() {
  token = ''
  el('dash').hidden = el('out').hidden = true
  el('login').hidden = false
}
function run(fn) {
  return async (e) => {
    e.preventDefault()
    el('msg').textContent = 'Đang tải…'
    try {
      await fn()
      el('msg').textContent = ''
    } catch (err) {
      el('msg').textContent = err.message
    }
  }
}
function table(key, headers, rows) {
  const t = document.createElement('table')
  t.className = 'table table-striped'
  for (const row of [headers, ...rows]) {
    const tr = t.insertRow()
    for (const value of row) tr.insertCell().append(value ?? '—')
  }
  el(key).replaceChildren(t)
}
function edit(key, row, field) {
  const b = document.createElement('button'),
    lock = key === 'users'
  b.className = 'btn btn-sm btn-outline-warning'
  b.textContent = lock ? (row.locked ? 'Mở khóa' : 'Khóa') : 'Sửa'
  b.onclick = run(async () => {
    let value = lock ? 1 - row.locked : prompt('Giá trị mới', row[field])
    if (
      value === null ||
      !confirm('Xác nhận thay đổi ' + (vi(row.name) || row.username) + '?')
    )
      return
    await api('admin/' + key + '/' + row.id, { value: Number(value) }, 'PATCH')
    await load()
  })
  return b
}
async function load() {
  const d = await api(
    'admin/dashboard?page=' +
      page +
      '&search=' +
      encodeURIComponent(el('search').value),
  )
  el('dash').hidden = el('out').hidden = false
  el('login').hidden = true
  el('stats').replaceChildren(
    ...['total', 'locked', 'heroes', 'trades'].map((k, i) => {
      const div = document.createElement('div')
      div.className = 'col-sm-3 fs-5'
      div.textContent =
        ['Tài khoản', 'Bị khóa', 'Nhân vật', 'Giao dịch'][i] +
        ' · ' +
        d.stats[k]
      return div
    }),
  )
  table(
    'users',
    ['ID', 'Tài khoản', 'Đăng nhập gần nhất', 'Quyền'],
    d.users.map((u) => [
      u.id,
      u.username,
      u.last_login && new Date(u.last_login).toLocaleString(),
      u.admin ? 'Admin' : edit('users', u, 'locked'),
    ]),
  )
  el('prev').disabled = page === 1
  el('next').disabled = d.users.length < 20 && d.heroes.length < 20
  for (const [k, f] of [
    ['items', 'price'],
    ['quests', 'gold'],
  ])
    table(
      k,
      ['Tên', 'Vàng', ''],
      d[k].map((i) => [vi(i.name), i[f], edit(k, i, f)]),
    )
  table(
    'history',
    ['Ngày', 'ID người dùng', 'Thao tác', 'Chi tiết'],
    d.history.map((a) => [
      new Date(a.created).toLocaleString(),
      a.actor,
      vi(a.action).replace(/^(edit|create) (.+)$/, (_, op, key) => (op === 'edit' ? 'Sửa ' : 'Tạo ') + vi(key)),
      historyDetail(a),
    ]),
  )
  dataset = d
  table(
    'heroes',
    ['ID', 'Tên', 'Tài khoản #', 'Nghề', 'Cấp', 'Khu vực', 'Vàng'],
    d.heroes.map((h) => [
      h.id,
      h.name,
      h.owner,
      vi(h.role_name),
      h.lvl,
      vi(d.regions[h.zone].name),
      h.gold,
    ]),
  )
  table(
    'roles',
    ['Nghề', 'Số nhân vật'],
    d.classes.map((c) => [vi(c.role_name), c.amount]),
  )
  days?.destroy()
  const activity = d.activity.reverse()
  days = new Chart(el('days'), {
    type: 'bar',
    data: {
      labels: activity.map((a) => a.day),
      datasets: [
        {
          label: 'Đăng ký',
          data: activity.map((a) => a.amount),
          backgroundColor: '#65d6b3',
        },
      ],
    },
  })
  renderCatalog()
  chart?.destroy()
  chart = new Chart(el('levels'), {
    type: 'bar',
    data: {
      labels: d.levels.map((l) => 'Cấp ' + l.lvl),
      datasets: [
        {
          label: 'Nhân vật',
          data: d.levels.map((l) => l.amount),
          backgroundColor: '#ffca51',
        },
      ],
    },
  })
}
el('login').onsubmit = run(async () => {
  const password = el('password').value
  el('password').value = ''
  const data = await api('auth/login', {
    identifier: el('user').value,
    password,
  })
  token = data.access
  if (!data.admin) {
    await api('auth/logout', {})
    reset()
    throw Error('Cần quyền quản trị')
  }
  await load()
})
el('out').onclick = run(async () => {
  try {
    await api('auth/logout', {})
  } finally {
    reset()
  }
})
el('filter').onsubmit = run(() => {
  page = 1
  return load()
})
el('prev').onclick = run(() => {
  page--
  return load()
})
el('next').onclick = run(() => {
  page++
  return load()
})
const fields = {
  name: 'Tên',
  hp: 'Máu',
  damage: 'Sát thương',
  speed: 'Tốc độ',
  gold: 'Vàng',
  xp: 'Kinh nghiệm',
  price: 'Giá',
  bonus: 'Chỉ số',
  kind: 'Loại',
  target: 'Quái (-1 = mọi loại)',
  goal: 'Số lượng',
  open_flag: 'Mở (0/1)',
  available: 'Bán (0/1)',
}
function renderCatalog() {
  const key = el('catalog').value,
    rows = dataset[key]
  el('newRow').hidden = !['items', 'quests'].includes(key)
  const keys = Object.keys(rows[0])
  table(
    'contents',
    [...keys.map((k) => fields[k] || 'ID'), ''],
    rows.map((r) => {
      const edit = document.createElement('button')
      edit.className = 'btn btn-sm btn-outline-info'
      edit.textContent = 'Chỉnh sửa'
      edit.onclick = () => editor(key, r)
      return [...keys.map((k) => k === 'name' ? catalogName(key, r[k]) : k === 'kind' ? vi(r[k]) : r[k]), edit]
    }),
  )
}
function editor(key, row) {
  const popup = el('popup')
  el('inputs').replaceChildren()
  const original =
    row ||
    (key === 'quests'
      ? { name: '', target: -1, goal: 1, xp: 50, gold: 20 }
      : { name: '', price: 20, bonus: 2, kind: 'ring' })
  for (const [k, v] of Object.entries(original)) {
    if (
      k === 'id' ||
      (row && ['target', 'kind'].includes(k)) ||
      (key === 'offers' && k === 'name')
    )
      continue
    const label = document.createElement('label')
    label.textContent = fields[k]
    const input = document.createElement(k === 'kind' ? 'select' : 'input')
    if (k === 'kind')
      for (const kind of [
        'weapon',
        'armor',
        'head',
        'legs',
        'boots',
        'offhand',
        'ring',
        'necklace',
        'mana',
        'potion',
        'material',
      ])
        input.add(new Option(vi(kind), kind))
    else input.type = typeof v === 'number' ? 'number' : 'text'
    input.required = true
    input.value = k === 'name' ? catalogName(key, v) : v
    input.name = k
    input.className = 'form-control mb-2'
    el('inputs').append(label, input)
  }
  el('editor').onsubmit = run(async () => {
    const data = {}
    for (const [k, v] of new FormData(el('editor')))
      data[k] = k === 'name' && v === catalogName(key, original[k]) ? original[k] : typeof original[k] === 'number' ? Number(v) : v
    popup.close()
    if (!confirm('Xác nhận lưu thay đổi?')) return
    await api(
      'admin/content/' + key + (row ? '/' + row.id : ''),
      data,
      row ? 'PATCH' : 'POST',
    )
    await load()
  })
  popup.showModal()
}
el('cancel').onclick = () => el('popup').close()
el('newRow').onclick = () => editor(el('catalog').value)
el('catalog').onchange = renderCatalog

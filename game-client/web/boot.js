const canvas = document.getElementById('canvas')
const info = document.getElementById('info')
var Module = {
  canvas,
  onRuntimeInitialized() {
    info.textContent = 'Con đường Hổ Phách'
    canvas.focus()
  },
  onAbort() {
    info.textContent = 'Không thể tải game. Vui lòng tải lại.'
  },
}
document.querySelector('#full').onclick = async () => {
  await canvas.requestFullscreen()
  canvas.focus()
}
canvas.oncontextmenu = (e) => e.preventDefault()
canvas.addEventListener('pointerdown', () => canvas.focus())
window.addEventListener('keydown', (e) => {
  if (
    document.activeElement === canvas &&
    ['Tab', 'Space', 'ArrowDown', 'ArrowUp'].includes(e.code)
  )
    e.preventDefault()
})

if (location.protocol === 'file:') {
  location.replace('http://127.0.0.1:3781/play/')
} else {
  const runtime = document.createElement('script')
  runtime.src = 'pixel.js'
  runtime.onerror = Module.onAbort
  document.body.appendChild(runtime)
}

const canvas = document.getElementById('canvas')
const info = document.getElementById('info')
var Module = {
  canvas,
  onRuntimeInitialized() {
    info.textContent = 'The Amber Trail'
    canvas.focus()
  },
  onAbort() {
    info.textContent = 'Không thể tải game. Vui lòng tải lại.'
  },
}
document.querySelector('#full').onclick = () => canvas.requestFullscreen()
canvas.oncontextmenu = (e) => e.preventDefault()
canvas.addEventListener('pointerdown', () => canvas.focus())
window.addEventListener('keydown', (e) => {
  if (
    document.activeElement === canvas &&
    ['Tab', 'Space', 'ArrowDown', 'ArrowUp'].includes(e.code)
  )
    e.preventDefault()
})

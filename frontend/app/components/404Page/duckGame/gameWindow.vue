<script setup lang="ts">
const gameWindow = ref<HTMLCanvasElement | null>(null)
let ctx: CanvasRenderingContext2D = null

let interval = null

const dt = 1000 / 30

const WIDTH = 500
const HEIGHT = 200
const GROUND_Y = 30
let groundOffset = 0

let playerImg: HTMLImageElement

let animationTimer = 0
let nextAnimationFrame = 2
let currentAnimationFrame = 1

const playStatus = ref<'Playing' | 'Not Playing' | 'Game Over'>('Not Playing')
const score = ref<number>(0)
const highscore = ref<number>(0)
const newHighscore = ref<boolean>(false)

let player = null

let key: string | null = null

interface Obstacle {
  x: number
  y: number
  h: number
  w: number
}

let obstacles: Obstacle[] = []

let obstacleTimer = 0
let nextObstacleTime = 1000
let minNextObstacleTime = 750
let maxNextObstacleTime = 3000

let obstacleSpeed = 6
let objectToDestroy = -1

const handleKeyDown = (e: KeyboardEvent) => {
  key = e.key
}

const handleKeyUp = (_e: KeyboardEvent) => {
  key = null
}

onMounted(() => {
  const savedHighscore = localStorage.getItem('highscore')
  if (savedHighscore) {
    highscore.value = Number(savedHighscore)
  }

  window.addEventListener('keydown', handleKeyDown)
  window.addEventListener('keyup', handleKeyUp)
})

onBeforeUnmount(() => {
  window.removeEventListener('keydown', handleKeyDown)
  window.removeEventListener('keyup', handleKeyUp)

  if (interval) {
    clearInterval(interval)
  }
})

const createPlayer = () => {
  return {
    size: 64,
    x: 10,
    y: 30,
    velY: 0,
    onGround: false,
    img: null
  }
}

const startGame = () => {
  ctx = gameWindow.value?.getContext('2d')

  if (!ctx) {
    console.log('Couldn\'t find canvas context')
    return
  }

  ctx.imageSmoothingEnabled = false

  playStatus.value = 'Playing'
  newHighscore.value = false
  score.value = 0

  groundOffset = 0

  playerImg = new Image()
  playerImg.src = '/duckGame/duck_run_1.png'

  player = createPlayer()

  obstacles = []

  obstacleTimer = 0
  nextObstacleTime = 1000
  minNextObstacleTime = 750
  maxNextObstacleTime = 3000

  obstacleSpeed = 6

  interval = setInterval(loop, dt)
}

const loop = () => {
  if (playStatus.value !== 'Playing') {
    return
  }

  clearScreen()
  renderGame()

  score.value += 1

  obstacleTimer += dt
  obstacleSpeed += 0.005

  groundOffset += obstacleSpeed

  if (obstacleTimer >= nextObstacleTime) {
    const height = Math.floor(Math.random() * 30) + 20

    obstacles.push({
      x: WIDTH,
      y: GROUND_Y,
      w: 20,
      h: height
    })

    obstacleTimer = 0
    nextObstacleTime = (Math.floor(Math.random() * (maxNextObstacleTime - minNextObstacleTime)) + minNextObstacleTime)

    if (maxNextObstacleTime > minNextObstacleTime) {
      maxNextObstacleTime -= 40
    }
    minNextObstacleTime -= 3
  }

  player.onGround = player.y <= GROUND_Y - 5

  if (!player.onGround) {
    player.velY -= 1.5
  } else {
    player.velY = 0
  }

  if (key === ' ' && player.onGround) {
    player.velY = 15
  }

  player.y += player.velY

  for (let i = 0; i < obstacles.length; i += 1) {
    obstacles[i].x -= obstacleSpeed

    if (obstacles[i].x < 0 - obstacles[i].w) {
      objectToDestroy = i
    }

    if (obstacles[i] && checkForCollision(obstacles[i])) {
      playStatus.value = 'Game Over'
      if (score.value > highscore.value) {
        highscore.value = score.value
        newHighscore.value = true
        localStorage.setItem('highscore', String(highscore.value))
      }
      clearInterval(interval)
    }
  }

  if (objectToDestroy != -1) {
    obstacles.splice(objectToDestroy, 1)
    objectToDestroy = -1
  }
}

const renderGame = () => {
  // Render ground
  ctx.fillStyle = 'white'
  ctx.fillRect(0, HEIGHT - GROUND_Y, WIDTH, 1)

  for (let x = -Math.floor(groundOffset % 40); x < WIDTH; x += 40) {
    ctx.fillRect(x, HEIGHT - GROUND_Y + 6, 6, 2)
    ctx.fillRect(x + 13, HEIGHT - GROUND_Y + 11, 5, 2)
  }

  ctx.fillStyle = 'green'
  for (let i = 0; i < obstacles.length; i++) {
    ctx.fillRect(obstacles[i].x, HEIGHT - obstacles[i].y - obstacles[i].h, obstacles[i].w, obstacles[i].h)
  }

  // Render player
  ctx.drawImage(playerImg, player.x, HEIGHT - player.y - player.size, 64, 64)

  if (player.onGround) {
    animationTimer += 1
    if (animationTimer > nextAnimationFrame) {
      currentAnimationFrame = currentAnimationFrame % 4 + 1
      animationTimer = 0
      playerImg.src = `/duckGame/duck_run_${currentAnimationFrame}.png`
    }
  } else {
    animationTimer = 0
    playerImg.src = '/duckGame/duck_jump.png'
  }
}

const clearScreen = () => {
  const canvas = gameWindow.value
  const ctx = canvas?.getContext('2d')

  if (!canvas || !ctx) {
    return
  }

  ctx.clearRect(0, 0, WIDTH, HEIGHT)
}

const checkForCollision = (obstacle: Obstacle) => {
  const pad = 4
  return (
    player.x + pad < obstacle.x + obstacle.w - pad
    && player.x + player.size - pad > obstacle.x + pad
    && player.y + pad < obstacle.y + obstacle.h - pad
    && player.y + player.size - pad > obstacle.y + pad
  )
}
</script>

<template>
  <div>
    <UCard class="w-full max-w-2xl mx-auto">
      <template #header>
        <div class="flex justify-between">
          <div class="flex gap-2 items-center justify-center">
            <UIcon
              name="i-ui-games"
              class="size-5 text-primary"
            />
            <span class="font-semibold">Duck Game</span>
          </div>
          <div class="flex items-center gap-2">
            <UBadge
              variant="soft"
              color="neutral"
              :label="`HIGHSCORE : ${String(highscore).padStart(5, '0')}`"
            />
            <UBadge
              variant="soft"
              color="primary"
              :label="`SCORE: ${String(score).padStart(5, '0')}`"
            />
          </div>
        </div>
      </template>

      <div class="relative flex justify-center">
        <div
          :class="[
            'absolute top-0 w-full h-full transition-all duration-500 bg-black rounded-lg',
            playStatus === 'Game Over' ? 'opacity-25' : 'opacity-0']"
        />
        <div
          v-if="playStatus === 'Game Over'"
          class="absolute w-full h-full z-10"
        >
          <div class="pt-10 text-3xl text-primary">
            GAME OVER
          </div>
          <UButton
            icon="i-ui-reload"
            variant="ghost"
            class="mt-10 items-center justify-center size-16"
            :ui="{
              leadingIcon: 'size-16'
            }"
            @click="startGame()"
          />
          <div
            v-if="newHighscore"
            class="pt-5 text-xs text-white"
          >
            NEW HIGHSCORE!!!
          </div>
        </div>
        <div
          v-else-if="playStatus === 'Not Playing'"
          class="absolute w-full h-full z-10 flex justify-center items-center"
        >
          <UButton
            icon="i-ui-play"
            variant="ghost"
            class="size-16 items-center justify-center"
            :ui="{
              leadingIcon: 'size-16'
            }"
            @click="startGame"
          />
        </div>
        <canvas
          ref="gameWindow"
          :width="WIDTH"
          :height="HEIGHT"
          class="w-full h-auto border border-default bg-elevated  rounded-lg [image-rendering:pixelated]"
        />
      </div>
    </UCard>
  </div>
</template>

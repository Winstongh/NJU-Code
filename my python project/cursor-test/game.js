// 游戏画布和上下文
const canvas = document.getElementById('gameCanvas');
const ctx = canvas.getContext('2d');
canvas.width = 800;
canvas.height = 600;

// 游戏状态
let gameState = 'playing'; // playing, gameOver, win
let score = 0;
let lives = 3;

// 游戏对象数组
let playerTank = null;
let enemies = [];
let playerBullets = [];
let enemyBullets = [];
let particles = [];

// 按键状态
const keys = {};

// 玩家坦克类
class PlayerTank {
    constructor(x, y) {
        this.x = x;
        this.y = y;
        this.width = 50;
        this.height = 50;
        this.speed = 5;
        this.angle = 0;
        this.lastShot = 0;
        this.shotDelay = 300;
    }

    update() {
        // 移动控制
        if (keys['ArrowLeft']) {
            this.x -= this.speed;
            this.angle = -Math.PI / 2;
        }
        if (keys['ArrowRight']) {
            this.x += this.speed;
            this.angle = Math.PI / 2;
        }
        if (keys['ArrowUp']) {
            this.y -= this.speed;
            this.angle = 0;
        }
        if (keys['ArrowDown']) {
            this.y += this.speed;
            this.angle = Math.PI;
        }

        // 边界检测
        this.x = Math.max(this.width / 2, Math.min(canvas.width - this.width / 2, this.x));
        this.y = Math.max(this.height / 2, Math.min(canvas.height - this.height / 2, this.y));

        // 射击
        if (keys[' ']) {
            const now = Date.now();
            if (now - this.lastShot > this.shotDelay) {
                this.shoot();
                this.lastShot = now;
            }
        }
    }

    shoot() {
        const bulletX = this.x + Math.cos(this.angle) * (this.height / 2 + 10);
        const bulletY = this.y + Math.sin(this.angle) * (this.height / 2 + 10);
        playerBullets.push(new Bullet(bulletX, bulletY, this.angle, 'player'));
    }

    draw() {
        ctx.save();
        ctx.translate(this.x, this.y);
        ctx.rotate(this.angle);

        // 坦克主体（绿色，更精致）
        ctx.fillStyle = '#27ae60';
        ctx.beginPath();
        ctx.roundRect(-this.width / 2, -this.height / 2, this.width, this.height, 8);
        ctx.fill();

        // 坦克边框
        ctx.strokeStyle = '#1e8449';
        ctx.lineWidth = 3;
        ctx.stroke();

        // 坦克炮管
        ctx.fillStyle = '#2ecc71';
        ctx.fillRect(this.width / 2 - 5, -8, 25, 16);
        ctx.strokeRect(this.width / 2 - 5, -8, 25, 16);

        // 坦克细节（履带）
        ctx.fillStyle = '#1e8449';
        ctx.fillRect(-this.width / 2, -this.height / 2, this.width, 6);
        ctx.fillRect(-this.width / 2, this.height / 2 - 6, this.width, 6);

        // 坦克标识（星星）
        ctx.fillStyle = '#fff';
        ctx.beginPath();
        ctx.arc(0, 0, 8, 0, Math.PI * 2);
        ctx.fill();

        ctx.restore();
    }
}

// 敌人坦克类
class EnemyTank {
    constructor(x, y) {
        this.x = x;
        this.y = y;
        this.width = 50;
        this.height = 50;
        this.speed = 1.5;
        this.direction = Math.random() > 0.5 ? 1 : -1;
        this.angle = this.direction > 0 ? Math.PI / 2 : -Math.PI / 2;
        this.lastShot = 0;
        this.shotDelay = 1500 + Math.random() * 1000;
        this.moveTimer = 0;
        this.moveDuration = 60 + Math.random() * 60;
    }

    update() {
        // 移动逻辑
        this.moveTimer++;
        if (this.moveTimer > this.moveDuration) {
            this.direction *= -1;
            this.angle = this.direction > 0 ? Math.PI / 2 : -Math.PI / 2;
            this.moveTimer = 0;
            this.moveDuration = 60 + Math.random() * 60;
        }

        this.x += this.speed * this.direction;

        // 边界检测并下移
        if (this.x < this.width / 2 || this.x > canvas.width - this.width / 2) {
            this.direction *= -1;
            this.angle = this.direction > 0 ? Math.PI / 2 : -Math.PI / 2;
            this.y += 30;
        }

        // 边界限制
        this.x = Math.max(this.width / 2, Math.min(canvas.width - this.width / 2, this.x));

        // 射击逻辑（朝向玩家）
        const now = Date.now();
        if (now - this.lastShot > this.shotDelay && playerTank) {
            const dx = playerTank.x - this.x;
            const dy = playerTank.y - this.y;
            const angle = Math.atan2(dy, dx);
            this.shoot(angle);
            this.lastShot = now;
            this.shotDelay = 1500 + Math.random() * 1000;
        }
    }

    shoot(angle) {
        const bulletX = this.x + Math.cos(angle) * (this.height / 2 + 10);
        const bulletY = this.y + Math.sin(angle) * (this.height / 2 + 10);
        enemyBullets.push(new Bullet(bulletX, bulletY, angle, 'enemy'));
    }

    draw() {
        ctx.save();
        ctx.translate(this.x, this.y);
        ctx.rotate(this.angle);

        // 坦克主体（红色，更精致）
        ctx.fillStyle = '#e74c3c';
        ctx.beginPath();
        ctx.roundRect(-this.width / 2, -this.height / 2, this.width, this.height, 8);
        ctx.fill();

        // 坦克边框
        ctx.strokeStyle = '#c0392b';
        ctx.lineWidth = 3;
        ctx.stroke();

        // 坦克炮管
        ctx.fillStyle = '#ec7063';
        ctx.fillRect(this.width / 2 - 5, -8, 25, 16);
        ctx.strokeRect(this.width / 2 - 5, -8, 25, 16);

        // 坦克细节（履带）
        ctx.fillStyle = '#c0392b';
        ctx.fillRect(-this.width / 2, -this.height / 2, this.width, 6);
        ctx.fillRect(-this.width / 2, this.height / 2 - 6, this.width, 6);

        // 敌人标识（X）
        ctx.strokeStyle = '#fff';
        ctx.lineWidth = 3;
        ctx.beginPath();
        ctx.moveTo(-8, -8);
        ctx.lineTo(8, 8);
        ctx.moveTo(8, -8);
        ctx.lineTo(-8, 8);
        ctx.stroke();

        ctx.restore();
    }
}

// 子弹类
class Bullet {
    constructor(x, y, angle, owner) {
        this.x = x;
        this.y = y;
        this.angle = angle;
        this.speed = 8;
        this.radius = 5;
        this.owner = owner; // 'player' or 'enemy'
    }

    update() {
        this.x += Math.cos(this.angle) * this.speed;
        this.y += Math.sin(this.angle) * this.speed;
    }

    draw() {
        ctx.save();
        ctx.fillStyle = this.owner === 'player' ? '#3498db' : '#e74c3c';
        ctx.strokeStyle = this.owner === 'player' ? '#2980b9' : '#c0392b';
        ctx.lineWidth = 2;
        ctx.beginPath();
        ctx.arc(this.x, this.y, this.radius, 0, Math.PI * 2);
        ctx.fill();
        ctx.stroke();
        ctx.restore();
    }

    isOffScreen() {
        return this.x < 0 || this.x > canvas.width || this.y < 0 || this.y > canvas.height;
    }
}

// 粒子效果类
class Particle {
    constructor(x, y) {
        this.x = x;
        this.y = y;
        this.vx = (Math.random() - 0.5) * 4;
        this.vy = (Math.random() - 0.5) * 4;
        this.life = 30;
        this.maxLife = 30;
    }

    update() {
        this.x += this.vx;
        this.y += this.vy;
        this.life--;
    }

    draw() {
        const alpha = this.life / this.maxLife;
        ctx.save();
        ctx.globalAlpha = alpha;
        ctx.fillStyle = '#f39c12';
        ctx.beginPath();
        ctx.arc(this.x, this.y, 3, 0, Math.PI * 2);
        ctx.fill();
        ctx.restore();
    }

    isDead() {
        return this.life <= 0;
    }
}

// 绘制沙漠背景
function drawBackground() {
    // 沙漠渐变背景
    const gradient = ctx.createLinearGradient(0, 0, 0, canvas.height);
    gradient.addColorStop(0, '#f4d03f');
    gradient.addColorStop(0.3, '#f39c12');
    gradient.addColorStop(0.6, '#d68910');
    gradient.addColorStop(1, '#b9770e');
    ctx.fillStyle = gradient;
    ctx.fillRect(0, 0, canvas.width, canvas.height);

    // 绘制沙丘纹理
    ctx.fillStyle = 'rgba(184, 119, 14, 0.3)';
    for (let i = 0; i < 5; i++) {
        ctx.beginPath();
        ctx.moveTo(i * 200, canvas.height);
        ctx.quadraticCurveTo(i * 200 + 100, canvas.height - 50 - i * 10, (i + 1) * 200, canvas.height);
        ctx.fill();
    }

    // 绘制一些沙粒效果
    ctx.fillStyle = 'rgba(255, 255, 255, 0.1)';
    for (let i = 0; i < 50; i++) {
        const x = (i * 37) % canvas.width;
        const y = (i * 23) % canvas.height;
        ctx.beginPath();
        ctx.arc(x, y, 1, 0, Math.PI * 2);
        ctx.fill();
    }
}

// 碰撞检测
function checkCollisions() {
    // 玩家子弹击中敌人
    for (let i = playerBullets.length - 1; i >= 0; i--) {
        const bullet = playerBullets[i];
        for (let j = enemies.length - 1; j >= 0; j--) {
            const enemy = enemies[j];
            const dx = bullet.x - enemy.x;
            const dy = bullet.y - enemy.y;
            const distance = Math.sqrt(dx * dx + dy * dy);
            if (distance < enemy.width / 2 + bullet.radius) {
                // 击中敌人
                createExplosion(enemy.x, enemy.y);
                enemies.splice(j, 1);
                playerBullets.splice(i, 1);
                score += 100;
                document.getElementById('score').textContent = score;
                break;
            }
        }
    }

    // 敌人子弹击中玩家
    for (let i = enemyBullets.length - 1; i >= 0; i--) {
        const bullet = enemyBullets[i];
        if (playerTank) {
            const dx = bullet.x - playerTank.x;
            const dy = bullet.y - playerTank.y;
            const distance = Math.sqrt(dx * dx + dy * dy);
            if (distance < playerTank.width / 2 + bullet.radius) {
                // 击中玩家
                createExplosion(playerTank.x, playerTank.y);
                enemyBullets.splice(i, 1);
                lives--;
                document.getElementById('lives').textContent = lives;
                if (lives <= 0) {
                    gameState = 'gameOver';
                    showGameOver('游戏结束！');
                }
            }
        }
    }

    // 敌人碰撞玩家
    if (playerTank) {
        for (let enemy of enemies) {
            const dx = playerTank.x - enemy.x;
            const dy = playerTank.y - enemy.y;
            const distance = Math.sqrt(dx * dx + dy * dy);
            if (distance < playerTank.width / 2 + enemy.width / 2) {
                gameState = 'gameOver';
                showGameOver('游戏结束！');
            }
        }
    }
}

// 创建爆炸效果
function createExplosion(x, y) {
    for (let i = 0; i < 10; i++) {
        particles.push(new Particle(x, y));
    }
}

// 显示游戏结束
function showGameOver(text) {
    const gameOverDiv = document.getElementById('gameOver');
    const gameOverText = document.getElementById('gameOverText');
    gameOverText.textContent = text;
    gameOverDiv.classList.remove('hidden');
}

// 初始化游戏
function initGame() {
    playerTank = new PlayerTank(canvas.width / 2, canvas.height - 80);
    enemies = [];
    playerBullets = [];
    enemyBullets = [];
    particles = [];
    score = 0;
    lives = 3;
    gameState = 'playing';
    document.getElementById('score').textContent = score;
    document.getElementById('lives').textContent = lives;
    document.getElementById('gameOver').classList.add('hidden');

    // 创建敌人
    for (let i = 0; i < 5; i++) {
        enemies.push(new EnemyTank(100 + i * 140, 60 + Math.floor(i / 3) * 80));
    }
}

// 游戏主循环
function gameLoop() {
    if (gameState === 'playing') {
        // 更新
        if (playerTank) {
            playerTank.update();
        }
        enemies.forEach(enemy => enemy.update());
        playerBullets.forEach(bullet => bullet.update());
        enemyBullets.forEach(bullet => bullet.update());
        particles.forEach(particle => particle.update());

        // 移除屏幕外的子弹
        playerBullets = playerBullets.filter(bullet => !bullet.isOffScreen());
        enemyBullets = enemyBullets.filter(bullet => !bullet.isOffScreen());
        particles = particles.filter(particle => !particle.isDead());

        // 碰撞检测
        checkCollisions();

        // 胜利条件
        if (enemies.length === 0) {
            gameState = 'win';
            showGameOver('恭喜胜利！');
        }
    }

    // 绘制
    drawBackground();
    if (playerTank) {
        playerTank.draw();
    }
    enemies.forEach(enemy => enemy.draw());
    playerBullets.forEach(bullet => bullet.draw());
    enemyBullets.forEach(bullet => bullet.draw());
    particles.forEach(particle => particle.draw());

    requestAnimationFrame(gameLoop);
}

// 键盘事件
window.addEventListener('keydown', (e) => {
    keys[e.key] = true;
    if (e.key === ' ') {
        e.preventDefault();
    }
});

window.addEventListener('keyup', (e) => {
    keys[e.key] = false;
});

// 重新开始游戏
function restartGame() {
    initGame();
}

// 添加 roundRect 支持（如果浏览器不支持）
if (!ctx.roundRect) {
    ctx.roundRect = function(x, y, width, height, radius) {
        this.beginPath();
        this.moveTo(x + radius, y);
        this.lineTo(x + width - radius, y);
        this.quadraticCurveTo(x + width, y, x + width, y + radius);
        this.lineTo(x + width, y + height - radius);
        this.quadraticCurveTo(x + width, y + height, x + width - radius, y + height);
        this.lineTo(x + radius, y + height);
        this.quadraticCurveTo(x, y + height, x, y + height - radius);
        this.lineTo(x, y + radius);
        this.quadraticCurveTo(x, y, x + radius, y);
        this.closePath();
    };
}

// 启动游戏
initGame();
gameLoop();

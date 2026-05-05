import math
import random
import pygame

pygame.init()

WIDTH, HEIGHT = 1100, 720
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Python 治愈系专属星球 动态星空")

TEXT_COLOR = (220, 235, 245)
font = pygame.font.SysFont("segoe ui", 20)


def create_gradient():
    surface = pygame.Surface((WIDTH, HEIGHT))
    top = (4, 8, 35)
    bottom = (10, 25, 60)
    for y in range(HEIGHT):
        t = y / (HEIGHT - 1)
        r = int(top[0] + (bottom[0] - top[0]) * t)
        g = int(top[1] + (bottom[1] - top[1]) * t)
        b = int(top[2] + (bottom[2] - top[2]) * t)
        pygame.draw.line(surface, (r, g, b), (0, y), (WIDTH, y))
    return surface


BACKGROUND = create_gradient()


class Star:
    def __init__(self):
        self.reset()

    def reset(self):
        self.x = random.uniform(0, WIDTH)
        self.y = random.uniform(0, HEIGHT)
        self.depth = random.uniform(0.3, 1.0)
        self.size = max(1, int(self.depth * random.uniform(0.8, 2.5)))
        self.twinkle_speed = random.uniform(0.6, 1.6)
        self.phase = random.uniform(0, math.pi * 2)

    def draw(self, surface, time_ms):
        alpha = 150 + math.sin(time_ms * 0.001 * self.twinkle_speed + self.phase) * 100
        alpha = max(40, min(255, int(alpha)))
        color = (190, 205, 255, alpha)
        pygame.draw.circle(surface, color, (int(self.x), int(self.y)), self.size)


STARS = [Star() for _ in range(220)]


def draw_starry_sky(target_surface, time_ms):
    target_surface.blit(BACKGROUND, (0, 0))
    star_surface = pygame.Surface((WIDTH, HEIGHT), pygame.SRCALPHA)
    for star in STARS:
        star.draw(star_surface, time_ms)
    target_surface.blit(star_surface, (0, 0))


def draw_planet(surface, center, radius, time_ms):
    planet_surface = pygame.Surface((radius * 4, radius * 4), pygame.SRCALPHA)
    cx, cy = planet_surface.get_width() // 2, planet_surface.get_height() // 2

    for i in range(6):
        layer_radius = radius - i * 12
        if layer_radius <= 0:
            continue
        color = (20, 70 + i * 25, 160 + i * 15, 230)
        pygame.draw.circle(planet_surface, color, (cx, cy), layer_radius)

    highlight_surface = pygame.Surface(planet_surface.get_size(), pygame.SRCALPHA)
    pygame.draw.circle(highlight_surface, (180, 220, 255, 120), (cx - radius // 3, cy - radius // 3), radius // 2)
    planet_surface.blit(highlight_surface, (0, 0), special_flags=pygame.BLEND_ADD)

    for band in range(15):
        angle = band * 0.4 + time_ms * 0.0002
        offset = math.sin(angle) * radius * 0.2
        color = (30, 110, 210, 60)
        pygame.draw.ellipse(
            planet_surface,
            color,
            (cx - radius * 1.3, cy - radius * 0.2 + offset, radius * 2.6, radius * 0.35),
            1,
        )

    glow_surface = pygame.Surface((radius * 6, radius * 6), pygame.SRCALPHA)
    glow_center = glow_surface.get_width() // 2
    for i in range(4):
        glow_alpha = max(10, 60 - i * 10)
        pygame.draw.circle(glow_surface, (40, 120, 255, glow_alpha), (glow_center, glow_center), radius + 80 + i * 30)

    ring_surface = pygame.Surface(planet_surface.get_size(), pygame.SRCALPHA)
    pygame.draw.ellipse(
        ring_surface,
        (120, 200, 255, 90),
        (cx - radius * 1.9, cy - radius * 0.3, radius * 3.8, radius * 0.7),
        3,
    )
    pygame.draw.ellipse(
        ring_surface,
        (80, 150, 255, 40),
        (cx - radius * 1.9, cy - radius * 0.3, radius * 3.8, radius * 0.7),
        0,
    )

    surface.blit(glow_surface, (center[0] - glow_center, center[1] - glow_center))
    surface.blit(planet_surface, (center[0] - cx, center[1] - cy))
    surface.blit(ring_surface, (center[0] - cx, center[1] - cy))


def draw_text(surface):
    lines = [
        "Python pygame 动态闪烁星空 + 蓝色星球",
        "带光晕和纹理的星球 星空背景代码",
        "Python 治愈系专属星球 动态星空代码",
    ]
    for idx, line in enumerate(lines):
        text = font.render(line, True, TEXT_COLOR)
        surface.blit(text, (25, 25 + idx * 28))


def main():
    clock = pygame.time.Clock()
    running = True
    planet_center = (WIDTH // 2, HEIGHT // 2 + 80)
    planet_radius = 180

    while running:
        dt = clock.tick(60)
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False

        time_ms = pygame.time.get_ticks()
        draw_starry_sky(screen, time_ms)
        draw_planet(screen, planet_center, planet_radius, time_ms)
        draw_text(screen)
        pygame.display.flip()

    pygame.quit()


if __name__ == "__main__":
    main()
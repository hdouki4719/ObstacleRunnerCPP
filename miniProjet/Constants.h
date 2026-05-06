#pragma once

// ── Fenêtre ──
const int   WINDOW_WIDTH = 1280;
const int   WINDOW_HEIGHT = 720;
const int   FPS = 60;

// ── Joueur ──
const float GRAVITY = 0.8f;
const float JUMP_FORCE = -16.0f;
const float PLAYER_SPEED = 5.0f;
const float NORMAL_HEIGHT = 80.0f;
const float CROUCH_HEIGHT = 40.0f;
const int   MAX_LIVES = 2;

// ── Sol ──
const float GROUND_Y = 560.0f;   // position Y du sol

// ── Jeu ──
const float GAME_DURATION = 60.0f;   // secondes pour finir

// ── Obstacles ──
const float OBS_MIN_SPEED = 4.0f;
const float OBS_MAX_SPEED = 9.0f;
const float OBS_SPAWN_INTERVAL = 2.0f; // secondes entre chaque spawn
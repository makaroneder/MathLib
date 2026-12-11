// Copyright (C) 2026  Mikołaj Staliński <mikistal45@gmail.com>
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include "Bullet.hpp"
#include "Shooter.hpp"
#include "../Shared/Map.hpp"
#include <Interfaces/ComparisionFunction.hpp>
#include <FileSystem/FileSystemUnion.hpp>
#include <Math/LinearInterpolation.hpp>
#include <FileSystem/Directory.hpp>
#include <WindowManager.hpp>
#include <DummyRenderer.hpp>
#include <Defer.hpp>
#include <iostream>

[[nodiscard]] MathLib::Aseprite LoadTexture(MathLib::FileSystem& fs, const MathLib::String& path) {
    MathLib::Aseprite ret;
    if (!ret.LoadFromPath(fs, path) || ret.IsEmpty()) MathLib::Panic("Failed to load "_M + path);
    return ret;
}
void AddBullet(MathLib::Array<Bullet>& bullets, const Bullet& bullet) {
    for (Bullet& tmp : bullets) {
        if (tmp.IsValid()) continue;
        tmp = bullet;
        return;
    }
    if (!bullets.Add(bullet)) MathLib::Panic("Failed to add bullet");
}
[[nodiscard]] bool CheckIfBlockExists(const MathLib::Sequence<Block>& blocks, const MathLib::Function<bool, Block, Block>& blockCompare, ssize_t x, ssize_t y) {
    const size_t index = blocks.BinarySearch(blockCompare, Block(x, y));
    return index != SIZE_MAX && blocks.AtUnsafe(index).path.GetSize();
}
void Main(int, char**, MathLib::FileSystem& rawFS, MathLib::WindowManager& windowManager) {
    // TODO: WalkingEnemy, WalkingEnemyRotation
    // TODO: AIHater, Alcoholic, Artist, CyberSecuritySpecialist, VibeCoder
    // TODO: Respawn, Vent, Gun, CrowbarAttack, CrowbarIcon, Font, Log
    MathLib::Directory dir1 = MathLib::Directory(rawFS, "Data/AAAI"_M);
    MathLib::Directory dir2 = MathLib::Directory(rawFS, "Data/MapGenerator"_M);
    MathLib::FileSystemUnion fs = MathLib::FileSystemUnion(dir1, dir2);
    const MathLib::String mapPath = "bin/Map.bin";
    const MathLib::Image ui = LoadTexture(fs, "UI.aseprite").AtUnsafe(0);
    const MathLib::Image cornerLeftTop = LoadTexture(fs, "Corner.aseprite").AtUnsafe(0);
    const MathLib::Image cornerLeftBottom = cornerLeftTop.RotateUpsideDown();
    const MathLib::Image cornerRightTop = cornerLeftTop.Mirror();
    const MathLib::Image cornerRightBottom = cornerLeftBottom.Mirror();
    const MathLib::Image hpImage = LoadTexture(fs, "HP.aseprite").AtUnsafe(0);
    const MathLib::Image ppImage = LoadTexture(fs, "PP.aseprite").AtUnsafe(0);
    const MathLib::Image playerIdleLeft = LoadTexture(fs, "PlayerIdle.aseprite").AtUnsafe(0);
    const MathLib::Image playerIdleRight = playerIdleLeft.Mirror();
    const MathLib::Image* playerIdle = &playerIdleLeft;
    const MathLib::Aseprite playerMovementLeft = LoadTexture(fs, "PlayerMovement.aseprite");
    const MathLib::Video playerMovementRight = playerMovementLeft.Mirror();
    MathLib::Animation playerMovementAnimation = &playerMovementLeft;
    const MathLib::Aseprite playerJumpLeft = LoadTexture(fs, "PlayerJump.aseprite");
    const MathLib::Video playerJumpRight = playerJumpLeft.Mirror();
    MathLib::Animation playerJumpAnimation = &playerJumpLeft;
    const MathLib::Aseprite bulletRight = LoadTexture(fs, "Bullet.aseprite");
    const MathLib::Video bulletLeft = bulletRight.Mirror();
    const MathLib::Video bulletDown = bulletRight.SwapXY();
    const MathLib::Video bulletUp = bulletDown.RotateUpsideDown();

    const MathLib::Video shooter = LoadTexture(fs, "Shooter.aseprite");
    const MathLib::Video shooterAttack = LoadTexture(fs, "ShooterAttack.aseprite");

    const size_t width = ui.GetWidth();
    const size_t height = ui.GetHeight();
    MathLib::Renderer* renderer = windowManager.MakeRenderer("AAAI", width, height);
    if (!renderer) MathLib::Panic("Failed to create renderer");
    defer(delete renderer);
    MathLib::DummyRenderer mapRenderer = MathLib::DummyRenderer(320, 320);
    const size_t uiPadX = (width - mapRenderer.GetWidth()) / 2;
    const size_t uiPadY = (height - mapRenderer.GetHeight()) / 2;
    const size_t sliderStartHeight = 94 + hpImage.GetHeight() / 2;
    const size_t sliderEndHeight = height - sliderStartHeight;
    const size_t centerX = width / 2;
    const size_t centerY = height / 2;
    const ssize_t cellSize = 32;
    MathLib::Array<Block> foreground;
    MathLib::Array<Block> background;
    MathLib::Array<Index> index;
    LoadMap(rawFS, mapPath, foreground, background, index);
    const MathLib::ComparisionFunction<Block> blockCompare = MathLib::ComparisionFunctionType::GreaterThan;
    const MathLib::ComparisionFunction<Index> indexCompare = MathLib::ComparisionFunctionType::GreaterThan;
    float offsetX = 0;
    float offsetY = 0;
    if (true) {
        const size_t playerIndex = index.BinarySearch(indexCompare, Index("PlayerIdle.aseprite"));
        if (playerIndex == SIZE_MAX) MathLib::Panic("No player detected");
        if (index.AtUnsafe(playerIndex).positions.GetSize() != 1) MathLib::Panic("More than 1 player present");
        offsetX = (index.AtUnsafe(playerIndex).positions.AtUnsafe(0).first - 4) * cellSize;
        offsetY = (index.AtUnsafe(playerIndex).positions.AtUnsafe(0).second - 4) * cellSize - playerIdle->GetHeight() / 2;
        const size_t playerBlock = foreground.BinarySearch(blockCompare, Block(index.AtUnsafe(playerIndex).positions.AtUnsafe(0)));
        foreground.AtUnsafe(playerBlock).path = "";
    }
    MathLib::Array<Shooter> shooters;
    if (true) {
        const size_t shooterIndex = index.BinarySearch(indexCompare, Index("Shooter.aseprite"));
        if (shooterIndex != SIZE_MAX) {
            const size_t size = index.AtUnsafe(shooterIndex).positions.GetSize();
            shooters = size;
            for (size_t i = 0; i < size; i++) {
                const size_t j = foreground.BinarySearch(blockCompare, Block(index.AtUnsafe(shooterIndex).positions.AtUnsafe(i)));
                if (j == SIZE_MAX) MathLib::Panic("Corrupted index");
                foreground.AtUnsafe(j).path = "";
                shooters.AtUnsafe(i) = Shooter(&shooter, &shooterAttack, index.AtUnsafe(shooterIndex).positions.AtUnsafe(i).first * cellSize, index.AtUnsafe(shooterIndex).positions.AtUnsafe(i).second * cellSize);
            }
        }
    }
    MathLib::Dictionary<MathLib::String, MathLib::Aseprite> cachedTextures;
    MathLib::Array<Bullet> bullets;
    const float speedX = 100;
    const float gravity = 100;
    const float maxHP = 100;
    const float maxPP = 100;
    const float maxAirTime = 0.5;
    int8_t moveX = 0;
    float airTime = 0;
    float hp = maxHP;
    float pp = maxPP;
    float prevTime = MathLib::GetTime();
    while (true) {
        const float time = MathLib::GetTime();
        const float deltaTime = time - prevTime;
        std::cout << "FPS: " << 1 / deltaTime << std::endl;
        prevTime = time;
        if (!renderer->CopyFromBuffer(ui)) MathLib::Panic("Failed to draw UI");
        mapRenderer.Fill(0);
        DrawMap(mapRenderer, cellSize, offsetX, offsetY, foreground, background, DrawMode::All, fs, cachedTextures);
        // TODO: Shooter logic
        for (const Shooter& shooter : shooters) shooter.Draw(mapRenderer, cellSize, offsetX, offsetY);    
        for (Bullet& bullet : bullets)
            if (!bullet.Draw(mapRenderer, offsetX, offsetY, deltaTime)) bullet = Bullet();
        if (!renderer->CopyImage(mapRenderer, centerX, centerY)) MathLib::Panic("Failed to draw map");
        renderer->DrawImage(cornerLeftTop, uiPadX - 2 + cornerLeftTop.GetWidth() / 2, uiPadY - 2 + cornerLeftTop.GetHeight() / 2);
        renderer->DrawImage(cornerRightTop, width - uiPadX - 5 + cornerLeftTop.GetWidth() / 2, uiPadY - 2 + cornerLeftTop.GetHeight() / 2);
        renderer->DrawImage(cornerLeftBottom, uiPadX - 2 + cornerLeftTop.GetWidth() / 2, height - uiPadY - 5 + cornerLeftTop.GetHeight() / 2);
        renderer->DrawImage(cornerRightBottom, width - uiPadX - 5 + cornerLeftTop.GetWidth() / 2, height - uiPadY - 5 + cornerLeftTop.GetHeight() / 2);
        renderer->DrawImage(hpImage, uiPadX / 2, MathLib::Lerp<float, float>(sliderEndHeight, sliderStartHeight, hp / maxHP));
        renderer->DrawImage(ppImage, width - uiPadX / 2, MathLib::Lerp<float, float>(sliderEndHeight, sliderStartHeight, pp / maxPP));
        bool fallsDown = false;
        if (true) {
            const ssize_t x = offsetX / cellSize + 4;
            const ssize_t y = (offsetY + playerIdle->GetHeight()) / cellSize + 4;
            fallsDown = !CheckIfBlockExists(foreground, blockCompare, x + 1, y) && !CheckIfBlockExists(foreground, blockCompare, x, y);
            if (airTime > 0) {
                airTime -= deltaTime;
                offsetY -= gravity * deltaTime;
            }
            if (fallsDown && airTime <= 0) offsetY += gravity * deltaTime;
        }
        if (moveX) offsetX += speedX * moveX * deltaTime;
        if (fallsDown) {
            playerJumpAnimation.Draw(*renderer, centerX, centerY);
            playerJumpAnimation.Update(deltaTime);
        }
        else if (moveX) {
            playerMovementAnimation.Draw(*renderer, centerX, centerY);
            playerMovementAnimation.Update(deltaTime);
        }
        else {
            renderer->DrawImage(*playerIdle, centerX, centerY);
            playerMovementAnimation.Reset();
        }
        if (!renderer->Update()) MathLib::Panic("Failed to update UI");
        const MathLib::Event event = renderer->GetEvent();
        if (event.type == MathLib::Event::Type::Quit) break;
        else if (event.type == MathLib::Event::Type::KeyPressed) switch (event.key) {
            case ' ': {
                if (!event.pressed || fallsDown) break;
                airTime = maxAirTime;
                break;
            }
            case 'a': {
                if (moveX != -1) {
                    playerJumpAnimation = &playerJumpLeft;
                    playerMovementAnimation = &playerMovementLeft;
                    playerIdle = &playerIdleLeft;
                }
                moveX = event.pressed ? -1 : 0;
                break;
            }
            case 'd': {
                if (moveX != 1) {
                    playerJumpAnimation = &playerJumpRight;
                    playerMovementAnimation = &playerMovementRight;
                    playerIdle = &playerIdleRight;
                }
                moveX = event.pressed ? 1 : 0;
                break;
            }
            case 'i': {
                if (event.pressed) AddBullet(bullets, Bullet(&bulletUp, offsetX, offsetY, Bullet::Type::Up));
                break;
            }
            case 'k': {
                if (event.pressed) AddBullet(bullets, Bullet(&bulletDown, offsetX, offsetY, Bullet::Type::Down));
                break;
            }
            case 'j': {
                if (event.pressed) AddBullet(bullets, Bullet(&bulletLeft, offsetX, offsetY, Bullet::Type::Left));
                break;
            }
            case 'l': {
                if (event.pressed) AddBullet(bullets, Bullet(&bulletRight, offsetX, offsetY, Bullet::Type::Right));
                break;
            }
            default: break;
        }
    }
}
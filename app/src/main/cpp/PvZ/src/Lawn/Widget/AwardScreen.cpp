/*
 * Copyright (C) 2023-2026  PvZ TV Touch Team
 *
 * This file is part of PlantsVsZombies-AndroidTV.
 *
 * PlantsVsZombies-AndroidTV is free software: you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or (at your
 * option) any later version.
 *
 * PlantsVsZombies-AndroidTV is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General
 * Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along with
 * PlantsVsZombies-AndroidTV.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "PvZ/Lawn/Widget/AwardScreen.h"
#include "PvZ/Lawn/Board/Board.h"
#include "PvZ/Lawn/LawnApp.h"
#include "PvZ/Lawn/Widget/GameButton.h"
#include "PvZ/Symbols.h"

void AwardScreen::MouseDown(int x, int y, int theClickCount) {
    Sexy::Rect aRect = {mStartButton->mX, mStartButton->mY, mStartButton->mWidth, mStartButton->mHeight};
    if (aRect.Contains(x, y)) {
        mApp->PlaySample(Sexy::SOUND_TAP);
    }
}

void AwardScreen::MouseUp(int x, int y, int theClickCount) {
    Sexy::Rect aRect = {mStartButton->mX, mStartButton->mY, mStartButton->mWidth, mStartButton->mHeight};
    if (aRect.Contains(x, y)) {
        StartButtonPressed();
    }
}


#include "PvZ/Lawn/LawnApp.h"
#include "PvZ/Lawn/System/PlayerInfo.h"
#include "PvZ/SexyAppFramework/Graphics/Font.h"
#include "PvZ/SexyAppFramework/Graphics/Graphics.h"
#include "PvZ/TodLib/Common/TodStringFile.h"

bool AwardScreen::IsPaperNote() {
    if (mApp != nullptr && mApp->IsAdventureMode() && mApp->mPlayerInfo != nullptr) {
        int lvl = mApp->mPlayerInfo->mLevel;
        if (lvl == 50 || lvl == 60) {
            return true;
        }
    }
    return old_AwardScreen_IsPaperNote(this);
}

void AwardScreen::Draw(Sexy::Graphics *g) {
    if (mApp == nullptr || mApp->mPlayerInfo == nullptr || !mApp->IsAdventureMode()) {
        old_AwardScreen_Draw(this, g);
        return;
    }
    int lvl = mApp->mPlayerInfo->mLevel;
    if (lvl == 50) {
        g->DrawImage(Sexy::IMAGE_ZOMBIE_NOTE, 160, 75);
        Sexy::Rect noteRect(240, 150, 320, 240);
        TodDrawStringWrapped(g, TodStringTranslate("[NOTE_WORLD5_5_10]"), noteRect, Sexy::FONT_BRIANNETOD16, Sexy::Color(20, 20, 20), DrawStringJustification::DS_ALIGN_LEFT, false);
        return;
    }
    if (lvl == 60) {
        mApp->mPlayerInfo->mLevel = 50;
        old_AwardScreen_Draw(this, g);
        mApp->mPlayerInfo->mLevel = 60;
        return;
    }
    if (lvl == 61) {
        mApp->mPlayerInfo->mLevel = 51;
        old_AwardScreen_Draw(this, g);
        mApp->mPlayerInfo->mLevel = 61;
        return;
    }
    old_AwardScreen_Draw(this, g);
    if (lvl == 55) {
        Sexy::Rect textRect(230, 390, 340, 80);
        TodDrawString(g, "你获得了额外图鉴！", 400, 355, Sexy::FONT_DWARVENTODCRAFT18, Sexy::Color(213, 159, 43), DrawStringJustification::DS_ALIGN_CENTER);
        TodDrawStringWrapped(g, "你现在可以查看僵尸图鉴中的第二页了。", textRect, Sexy::FONT_BRIANNETOD16, Sexy::Color(40, 50, 90), DrawStringJustification::DS_ALIGN_CENTER, false);
    } else if (lvl >= 51 && lvl <= 59 && lvl != 55) {
        TodDrawString(g, "钱袋（3颗钻石）", 400, 355, Sexy::FONT_DWARVENTODCRAFT18, Sexy::Color(213, 159, 43), DrawStringJustification::DS_ALIGN_CENTER);
        TodDrawString(g, "获得 3000 金币！", 400, 405, Sexy::FONT_BRIANNETOD16, Sexy::Color(40, 50, 90), DrawStringJustification::DS_ALIGN_CENTER);
    }
}

void AwardScreen::StartButtonPressedHook() {
    if (mApp != nullptr && mApp->IsAdventureMode() && mApp->mPlayerInfo != nullptr) {
        int nextLevel = mApp->mPlayerInfo->mLevel;
        if (nextLevel == 50) {
            old_AwardScreen_StartButtonPressed(this);
            return;
        }
        if (nextLevel >= 51 && nextLevel <= 60) {
            if (nextLevel == 55) {
                mApp->mPlayerInfo->SetFlag(1 << 20, true);
            } else if (nextLevel != 60) {
                mApp->mPlayerInfo->AddCoins(300);
            }
            mApp->mPlayerInfo->SaveDetails();
            mApp->KillAwardScreen();
            mApp->PreNewGame(GameMode::GAMEMODE_ADVENTURE, false);
            return;
        }
        if (nextLevel >= 61) {
            mApp->mPlayerInfo->mLevel = 51;
            old_AwardScreen_StartButtonPressed(this);
            return;
        }
    }
    old_AwardScreen_StartButtonPressed(this);
}

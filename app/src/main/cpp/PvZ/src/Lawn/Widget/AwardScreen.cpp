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

inline void SyncWonLevelFromPending(LawnApp *mApp) {
    if (mApp != nullptr && mApp->IsAdventureMode() && mApp->mPlayerInfo != nullptr && gLastWonAdventureLevel >= 50 && gLastWonAdventureLevel <= 60) {
        mApp->mPlayerInfo->mLevel = gLastWonAdventureLevel + 1;
        if (gLastWonAdventureLevel == 50 && gPreLevelFlags >= 0) {
            mApp->mPlayerInfo->mFlags = gPreLevelFlags;
            gPreLevelFlags = -1;
        }
    }
}

bool AwardScreen::IsPaperNote() {
    if (gInWorld6Ending || mAwardType == AwardType::AWARD_CREDITS_ZOMBIENOTE || mAwardType == AwardType::AWARD_PRECREDITS_ZOMBIENOTE) {
        return true;
    }
    SyncWonLevelFromPending(mApp);
    if (mApp != nullptr && mApp->IsAdventureMode() && mApp->mPlayerInfo != nullptr) {
        int lvl = mApp->mPlayerInfo->mLevel;
        if (lvl == 50 || lvl == 60) {
            return true;
        }
    }
    return old_AwardScreen_IsPaperNote(this);
}

void AwardScreen::DrawBottom(Sexy::Graphics *g, const pvzstl::string &theTitle, const pvzstl::string &theName, const pvzstl::string &theDescription) {
    if (gAwardAlmanacPage2) {
        pvzstl::string customDesc("你现在可以浏览僵尸图鉴中的第二页了");
        old_AwardScreen_DrawBottom(this, g, theTitle, theName, customDesc);
        return;
    }
    old_AwardScreen_DrawBottom(this, g, theTitle, theName, theDescription);
}

void AwardScreen::Draw(Sexy::Graphics *g) {
    if (gInWorld6Ending || mAwardType == AwardType::AWARD_CREDITS_ZOMBIENOTE || mAwardType == AwardType::AWARD_PRECREDITS_ZOMBIENOTE) {
        int savedLevel = (mApp != nullptr && mApp->mPlayerInfo != nullptr) ? mApp->mPlayerInfo->mLevel : 1;
        AwardType savedType = mAwardType;
        if (mApp != nullptr && mApp->mPlayerInfo != nullptr) {
            mApp->mPlayerInfo->mLevel = 1;
        }
        if (mAwardType == AwardType::AWARD_FORLEVEL) {
            mAwardType = AwardType::AWARD_PRECREDITS_ZOMBIENOTE;
        }
        old_AwardScreen_Draw(this, g);
        if (mApp != nullptr && mApp->mPlayerInfo != nullptr) {
            mApp->mPlayerInfo->mLevel = savedLevel;
        }
        mAwardType = savedType;
        return;
    }
    SyncWonLevelFromPending(mApp);
    if (mApp == nullptr || mApp->mPlayerInfo == nullptr || !mApp->IsAdventureMode()) {
        old_AwardScreen_Draw(this, g);
        return;
    }
    int lvl = mApp->mPlayerInfo->mLevel;
    if (lvl == 50) {
        old_AwardScreen_Draw(this, g);
        int coverH = (mStartButton != nullptr) ? (mStartButton->mY - 4) : 480;
        g->SetColor(Sexy::Color(0, 0, 0));
        g->FillRect(Sexy::Rect(0, 0, 800, coverH));
        g->SetColorizeImages(false);
        g->DrawImage(Sexy::IMAGE_ZOMBIE_NOTE, 160, 75);
        Sexy::Rect noteRect(240, 150, 320, 240);
        TodDrawStringWrapped(g, TodStringTranslate("[NOTE_WORLD5_5_10]"), noteRect, Sexy::FONT_BRIANNETOD16, Sexy::Color(20, 20, 20), DrawStringJustification::DS_ALIGN_LEFT, false);
        return;
    }
    if (lvl == 55) {
        gAwardAlmanacPage2 = true;
        mApp->mPlayerInfo->mLevel = 15;
        old_AwardScreen_Draw(this, g);
        mApp->mPlayerInfo->mLevel = 55;
        gAwardAlmanacPage2 = false;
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
    if (lvl >= 51 && lvl <= 59) {
        gAwardSeedLevelOverride = lvl - 1;
        mApp->mPlayerInfo->mLevel = 2;
        old_AwardScreen_Draw(this, g);
        mApp->mPlayerInfo->mLevel = lvl;
        gAwardSeedLevelOverride = -1;
        return;
    }
    old_AwardScreen_Draw(this, g);
}

void AwardScreen::StartButtonPressedHook() {
    if (gInWorld6Ending || mAwardType == AwardType::AWARD_CREDITS_ZOMBIENOTE || mAwardType == AwardType::AWARD_PRECREDITS_ZOMBIENOTE) {
        gInWorld6Ending = false;
        gLastWonAdventureLevel = -1;
        if (mApp != nullptr && mApp->mPlayerInfo != nullptr) {
            mApp->mPlayerInfo->mLevel = 1;
            mApp->mPlayerInfo->SaveDetails();
        }
        if (mAwardType == AwardType::AWARD_FORLEVEL) {
            mAwardType = AwardType::AWARD_PRECREDITS_ZOMBIENOTE;
        }
        old_AwardScreen_StartButtonPressed(this);
        return;
    }
    SyncWonLevelFromPending(mApp);
    gLastWonAdventureLevel = -1;
    if (mApp != nullptr && mApp->IsAdventureMode() && mApp->mPlayerInfo != nullptr) {
        int nextLevel = mApp->mPlayerInfo->mLevel;
        if (nextLevel == 50) {
            old_AwardScreen_StartButtonPressed(this);
            return;
        }
        if (nextLevel >= 51 && nextLevel <= 60) {
            if (nextLevel == 55) {
                mApp->mPlayerInfo->SetFlag(1 << 20, true);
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

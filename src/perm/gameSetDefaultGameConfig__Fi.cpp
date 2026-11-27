// Retail keeps the stores in source order; ours schedules some of them up. Try the orders of the option stores.
void gameSetDefaultGameConfig(int which)
{
    if (which == -1) {
        PERM_LINESWAP(
        soundSfxVolume = MC_GameConfig.sfxVolume = 0.5f;
        soundMusicVolume = MC_GameConfig.musicVolume = 0.5f;
        )
        soundUpdateMusicVolume();
        PERM_LINESWAP(
        commRecord = 0.8f;
        commThresh = 0.25f;
        commPlayback = 0.5f;
        commEnable = MC_GameConfig.commEnable = 1;
        MC_GameConfig.dialogText = DLG_ShowDialogText = 1;
        MC_GameConfig.subtitles = subtitlesOn = 1;
        MC_GameConfig.damageDisplay = damageDisplayOn = 1;
        soundStereoEnable = MC_GameConfig.stereo = 1;
        padVibrationEnable = MC_GameConfig.vibration = 1;
        g_BloodLevel = MC_GameConfig.bloodLevel = 0;
        engineBrightnessCorrection = MC_GameConfig.brightness = 0.5f;
        gameMultiPlayerMarkersOn = MC_GameConfig.multiPlayerMarkers = 1;
        gameReverseCameraYaw = MC_GameConfig.reverseCameraYaw = 0;
        gameCombatCamera = MC_GameConfig.combatCamera = 1;
        chatOn = MC_GameConfig.chat = 1;
        MC_GameConfig.f00 = 0;
        MC_GameConfig.commRecord = 0.8f;
        MC_GameConfig.commThresh = 0.25f;
        MC_GameConfig.commPlayback = 0.5f;
        MC_GameConfig.commEcho = 0;
        commEcho = 0;
        )
    }
    for (int i = 0; i < 4; i++) {
        if (which == -1 || i == which) {
            ButtonSet *b = &MC_GameConfig.buttons[i];
            if (controlStyle == 1) {
                b->energyPotion = 1;
                b->attack = 0x40;
                b->spell1 = 0x20;
                b->spell2 = 0x10;
            } else if (controlStyle == 0) {
                b->energyPotion = 1;
                b->attack = 0x20;
                b->spell1 = 0x10;
                b->spell2 = 0x40;
            } else
                continue;
            b->action = 0x80;
            b->automap = 0x400;
            b->block = 8;
            b->healthPotion = 2;
            b->weaponToggle = 4;
        }
    }
}

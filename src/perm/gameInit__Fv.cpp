// Steer the control-style blocks (register numbering of the constants) and the order of the option stores.
void gameInit(void)
{
    engineAddTask(gameCameraTask, 0xB, (char *)D_00484EB0, 0);
    engineAddTask(gameDrawWorld, 0x1E, (char *)D_0046C9A0, 1);
    if (controlStyle == 1) {
        PERM_LINESWAP(
        dropButton = 0x10;
        infoButton = 0x80;
        dropButtonFontChar = 0x7C;
        infoButtonFontChar = 0x7D;
        padAcceptButtonFontChar = 0x7E;
        padBackButtonFontChar = 0x7B;
        padAcceptButton = 0x40;
        padBackButton = 0x20;
        equipButton = 0x40;
        equipButtonFontChar = 0x7E;
        )
    } else if (controlStyle == 0) {
        PERM_LINESWAP(
        dropButton = 0x80;
        dropButtonFontChar = 0x7C;
        padAcceptButtonFontChar = 0x7B;
        padBackButtonFontChar = 0x7E;
        padAcceptButton = 0x20;
        padBackButton = 0x140;
        equipButton = 0x20;
        equipButtonFontChar = 0x7B;
        )
    }
    for (int i = 0; i < 4; i++) {
        weaponToggleButton[i] = MC_GameConfig.buttons[i].weaponToggle;
        attackButton[i] = MC_GameConfig.buttons[i].attack;
        spellButton1[i] = MC_GameConfig.buttons[i].spell1;
        spellButton2[i] = MC_GameConfig.buttons[i].spell2;
        actionButton[i] = MC_GameConfig.buttons[i].action;
        automapButton[i] = MC_GameConfig.buttons[i].automap;
        blockButton[i] = MC_GameConfig.buttons[i].block;
        healthPotionButton[i] = MC_GameConfig.buttons[i].healthPotion;
        energyPotionButton[i] = MC_GameConfig.buttons[i].energyPotion;
    }
    soundSfxVolume = MC_GameConfig.sfxVolume;
    soundMusicVolume = MC_GameConfig.musicVolume;
    soundUpdateMusicVolume();
    commEcho = MC_GameConfig.commEcho;
    soundStereoEnable = MC_GameConfig.stereo;
    engineBrightnessCorrection = MC_GameConfig.brightness;
    padVibrationEnable = MC_GameConfig.vibration;
    DLG_ShowDialogText = MC_GameConfig.dialogText;
    subtitlesOn = MC_GameConfig.subtitles;
    damageDisplayOn = MC_GameConfig.damageDisplay;
    gameMultiPlayerMarkersOn = MC_GameConfig.multiPlayerMarkers;
    gameReverseCameraYaw = MC_GameConfig.reverseCameraYaw;
    gameCombatCamera = MC_GameConfig.combatCamera;
    PERM_LINESWAP(
    chatOn = MC_GameConfig.chat;
    commRecord = MC_GameConfig.commRecord;
    commThresh = MC_GameConfig.commThresh;
    commPlayback = MC_GameConfig.commPlayback;
    commEnable = MC_GameConfig.commEnable;
    g_BloodLevel = MC_GameConfig.bloodLevel;
    )
    lumpLoad((char *)D_0046C530);
    helpMessageInit();
    gameResetGameState();
    animSetSpecialSoundHandler(specialSoundHandler);
    worldSetLightHaloTexture(haloTexture2);
}

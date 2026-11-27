// Retail loads stereo, sfx, music, blood level, brightness first, then the rest in field order; the blood level's load
// always comes out first or last by hand. Let the permuter try the statement orders.
void gamePushConfig()
{
    PERM_LINESWAP(
    pushedConfig.stereo = soundStereoEnable;
    pushedConfig.sfxVolume = soundSfxVolume;
    pushedConfig.musicVolume = soundMusicVolume;
    pushedConfig.bloodLevel = g_BloodLevel;
    pushedConfig.brightness = engineBrightnessCorrection;
    )
    PERM_LINESWAP(
    pushedConfig.vibration = padVibrationEnable;
    pushedConfig.dialogText = DLG_ShowDialogText;
    pushedConfig.subtitles = subtitlesOn;
    pushedConfig.damageDisplay = damageDisplayOn;
    )
    pushedConfig.multiPlayerMarkers = gameMultiPlayerMarkersOn;
    pushedConfig.combatCamera = gameCombatCamera;
    pushedConfig.reverseCameraYaw = gameReverseCameraYaw;
    pushedConfig.chat = chatOn;
    pushedConfig.commRecord = commRecord;
    pushedConfig.commThresh = commThresh;
    pushedConfig.commPlayback = commPlayback;
    pushedConfig.commEcho = commEcho;
    pushedConfig.commEnable = commEnable;
}

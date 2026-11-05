// retail loads the 0x10A byte of the launch info before the word at 0x128 (statement order of the per-peer copy)
void netStartNetworkGameInit()
{
    nmPartners = 0;
    if (netBroadCastStart) {
        int cfg[16];

        memset(cfg, 0, 0x40);
        cfg[1] = 0xBB8;
        cfg[0] = 0;
        broadcastConnection = sceInetCreate(cd_004F3E90, g_net_buf, cfg);
        sceInetOpen(cd_004F3E90, g_net_buf, broadcastConnection, 0x3E8);
        partners[0].ip[0] = myaddr[4];
        partners[0].ip[1] = myaddr[5];
        partners[0].ip[2] = myaddr[6];
        partners[0].ip[3] = myaddr[7];
        partners[0].isLocal = 1;
        nmPartners = 1;
        for (int i = 0; i < 4; i++)
            partners[i].peerFrame = 1;
        return;
    }
    if (netGameLaunchInfo.flags & 2)
        MC_BuildPackedPlayer(playerSelectInfo, 0);
    if (netGameLaunchInfo.flags & 6) {
        PlayerGold tmp;
        PlayerGold *storage = MC_GetTempPlayerStorage(0);

        tmp = *storage;
        storage[netGameLaunchInfo.peerIndex] = tmp;
    }
    lnet_buf = (int)memAlloc(0x8000, (char *)D_004609B0);
    int cfg2[16];
    memset(cfg2, 0, 0x40);
    cfg2[1] = 0xBB8;
    cfg2[0] = 0;
    udpLaunchConnection = sceInetCreate(cd_004F3E90, g_net_buf, cfg2);
    sceInetOpen(cd_004F3E90, (void *)lnet_buf, udpLaunchConnection, 0x3E8);
    hostLaunchMask = -1;
    currentTime = 0;
    lastPingTime = 0;
    netNewLaunchMaybeQuit = 0;
    netNewLaunchMaybeLaunch = 0;
    hostForcedLaunch = 0;
    hostStartedWithoutMe = 0;
    netLaunchTimer = 0;
    netLaunchExpirationCount = 0;
    for (int i = 0; i < netGameLaunchInfo.numPeers; i++) {
        memset(&launchPeers[i], 0, sizeof(LaunchPeer));
        if (i != netGameLaunchInfo.peerIndex) {
            if (netGameLaunchInfo.peerIndex == netGameLaunchInfo.hostIndex ||
                (i < netGameLaunchInfo.peerIndex && netGameLaunchInfo.hostIndex != i))
                launchPeers[i].flags |= 1;
            launchPeers[i].state = 0;
        }
        PERM_LINESWAP(
        launchPeers[i].addr0.ip[0] = netGameLaunchInfo.addrA[i][3];
        launchPeers[i].word30 = netGameLaunchInfo.word128[i];
        launchPeers[i].addr0.ip[1] = netGameLaunchInfo.addrA[i][2];
        launchPeers[i].addr0.ip[2] = netGameLaunchInfo.addrA[i][1];
        launchPeers[i].addr0.ip[3] = netGameLaunchInfo.addrA[i][0];
        launchPeers[i].addr2.ip[0] = netGameLaunchInfo.addrB[i][3];
        launchPeers[i].addr2.ip[1] = netGameLaunchInfo.addrB[i][2];
        launchPeers[i].addr2.ip[2] = netGameLaunchInfo.addrB[i][1];
        launchPeers[i].addr2.ip[3] = netGameLaunchInfo.addrB[i][0];
        launchPeers[i].word34 = netGameLaunchInfo.word138[i];
        )
        *(AddrBlob *)&launchPeers[i].addr1 = *(AddrBlob *)&launchPeers[i].addr0;
        launchPeers[i].word38 = launchPeers[i].word30;
        launchPeers[i].id = i;
        launchPeers[i].f44 = 0;
        launchPeers[i].f64 = 0;
    }
    LaunchPeer *self = &launchPeers[netGameLaunchInfo.peerIndex];
    PlayerGold me;

    if (netGameLaunchInfo.flags & 1) {
        if (!(netGameLaunchInfo.flags & 6)) {
            PlayerGold *storage = MC_GetTempPlayerStorage(0);

            MC_ByteCopy(storage, MC_GetRamPlayerPtr(0), 0x5DB0);
            MC_GetTempPlayerStorage(0)->creature = 0;
        }
    }
    MC_ConvertTempPlayerToReal(0);
    me = player[0];
    strcpy(self->name, me.name);
    self->texIndex = me.texIndex;
    self->look[0] = me.look0;
    self->look[1] = me.look1;
    self->look[2] = me.look3;
    self->look[3] = me.look2;
    for (int i = 0; i < 4; i++)
        self->color[i] = me.color[i].v;
    self->level = me.level;
    self->gold = me.gold;
    int *cfg = (int *)&MC_GameConfig;
    for (int i = 0; i < 14; i++)
        self->buttons.w[i] = cfg[13 + i];
    if ((netGameLaunchInfo.flags & 1) && (netGameLaunchInfo.flags & 6))
        self->difficulty = gameDifficulty;
    if (isModem)
        self->packetSize = 0x200;
    else
        self->packetSize = 0x514;
    if ((netGameLaunchInfo.flags & 1) && !(netGameLaunchInfo.flags & 6))
        compressSize = MC_NetPack();
    else
        compressSize = -1;
    if ((netGameLaunchInfo.flags & 2))
        self->dataSize = 0x29;
    else if ((netGameLaunchInfo.flags & 4))
        self->dataSize = 0x5DB0;
    else if ((netGameLaunchInfo.flags & 1))
        self->dataSize = compressSize;
}

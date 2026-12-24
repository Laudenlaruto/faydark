// Unit main/soundFlushCommandBuffer: streams, channels and the command queue of the IOP sound driver.
#include "sound.h"

extern char D_00474630[];       // "mouth.vat", the file of the global dialogs

// Plays a music track of the global dialog table on stream 0, looped and at the ducked volume.
void soundStartGlobalMusic(char *name, int flags)
{
    flags |= 2;
    if (soundMusicVolume < 0.05f)
        return;
    int f = flags | 0x20;
    soundSetStreamVolume(0, musicDuckAmount * soundMusicVolume * 0.46875f);
    DialogDirEntry *d = soundFindGlobalDialog(name);
    if (d && d[1].start != d->start)
        soundStartStream(0, D_00474630, f, d->start, d[1].start - d->start, d->f44, d->f48, d->f4C);
}

#ifdef NONMATCHING
// 36/41: retail stores the batch command as id, type, count, value.
// Retunes a playing channel.
void soundChangePitch(int id, float speed)
{
    if (id == -1)
        return;
    soundBatchCommand(1, channelVoiceInfo[id].core | (channelVoiceInfo[id].voice << 1) | 0x200, (int)(channelInfo[id].sound->pitch * speed));
}
#endif

// Turns the music down while a dialog plays on stream 2, and back up after it, a step per frame.
void runMusicDucking(void)
{
    float old = musicDuckAmount;
    if (soundGetStreamPlayStatus(2) & 0x20)
        desiredMusicDuckAmount = 0.20000005f;
    desiredMusicDuckAmount += 0.016666666f;
    if (desiredMusicDuckAmount > 1.0f) desiredMusicDuckAmount = 1.0f;
    if (desiredMusicDuckAmount < musicDuckAmount) {
        musicDuckAmount -= 0.01f;
        if (musicDuckAmount < desiredMusicDuckAmount) musicDuckAmount = desiredMusicDuckAmount;
    }
    if (musicDuckAmount < desiredMusicDuckAmount) {
        musicDuckAmount += 0.01f;
        if (musicDuckAmount > desiredMusicDuckAmount) musicDuckAmount = desiredMusicDuckAmount;
    }
    if (musicDuckAmount != old && (soundGetStreamPlayStatus(0) & 0x20))
        soundSetStreamVolume(0, musicDuckAmount * soundMusicVolume * 0.46875f);
}

#ifdef NONMATCHING
// 60/62: retail forms the two element addresses in the other order.
// The state bits of a stream: what was asked for, or the flags of the part that plays.
int soundGetStreamPlayStatus(int id)
{
    sceSifCallRpc(gCd, 0x50, 0, &sbuffin, 0, sbuff_007DD840, 0x40, 0, 0);
    if (sbuff_007DD840[id].a != sbuff_007DD840[id].b)
        return stream[id].mask | 1;
    if (stream[id].active > 0)
        return stream[id].mask | 1;
    if (stream[id].count > 0 && !(stream[id].part[0].flags & 8))
        return stream[id].part[0].flags | 1;
    return 0;
}
#endif

// Releases the first part that waits to be continued, or sends the pending continuation to the IOP.
void soundContinueStreamRightNow(int id)
{
    StreamSlot *s = &stream[id];
    int i;
    for (i = 0; i < s->count; i++) {
        if (s->part[i].flags & 8) {
            s->part[i].flags &= ~8;
            break;
        }
    }
    if (i == 0 && s->pending) {
        StreamRequest m;
        m.stream = id;
        m.addr = s->pending;
        m.size = s->size;
        m.volume = s->volume;
        m.cont = 1;
        sbuffin = m;
        sceSifCallRpc(gCd, 0x40, 0, &sbuffin, 0x10, sbuff_007DD840, 0x40, 0, 0);
        s->pending = 0;
    }
}

// VIRealmInterface: the client left the game.
class VIRealmInterface {
public:
    void Reset();
    void clientLeaveGame();

    char pad0[0xD8C];
    int inGame;         // 0xD8C
};

void VIRealmInterface::clientLeaveGame()
{
    inGame = 0;
    Reset();
}

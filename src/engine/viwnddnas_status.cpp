// VIWndDnas status.
struct VIDnasStatus {
    float v[4];
};

class VIWndDnas {
public:
    char pad0[0x480];
    VIDnasStatus status;    // 0x480
    VIDnasStatus Status();
};

VIDnasStatus VIWndDnas::Status()
{
    return status;
}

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

#ifdef NONMATCHING
// retail has jr; nop after the last sdr, ours fills the delay slot.
VIDnasStatus VIWndDnas::Status()
{
    return status;
}
#endif

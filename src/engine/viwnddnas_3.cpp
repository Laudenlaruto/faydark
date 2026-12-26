// srs/VIWndDnas.

struct sceDNAS2Status {
    int a[4];
};

class VIWndDnas {
public:
    void SetStatus(sceDNAS2Status status);
    char unknown0[0x480];
    sceDNAS2Status status;
};

void VIWndDnas::SetStatus(sceDNAS2Status s)
{
    status = s;
}

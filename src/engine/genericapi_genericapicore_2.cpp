// Small accessors of srs/GenericAPI_GenericAPICore_2. The classes are partial: only the members these functions touch.

class GenericAPI {
public:

    class GenericAPICore {
    public:
        void resumeProcessing();

        char pad0[0x5C - 0x0];
        int f5C;
    };
};

void GenericAPI::GenericAPICore::resumeProcessing()
{
    f5C = 0;
}

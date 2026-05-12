#define FMT_HEADER_ONLY
#include "graphics.h"
#include "camerachooser.h"

using namespace std;
using namespace mssm;

int main()
{
    Graphics g("Hello Graphics!", 1024, 768);

    int deviceId = -1;
    int formatId = -1;


    CameraInfo camInfo(g);

    Camera cam(g);

    FormatInfo format;

    if (deviceId >= 0 && deviceId < camInfo.numDevices() &&
        formatId >= 0 && formatId < camInfo.formats(deviceId).size()) {
        format = camInfo.formats(deviceId)[formatId];
    }


    if (chooseCamera(g, format)) {
        cam.open(format);
    }

    Image img(g, 10, 10, RED, true);

    while (g.draw()) {
        if (!g.isDrawable()) {
            continue;
        }

        if (g.onKeyPress(' ')) {
            img = cam.capture();
        }

        g.image({0,0}, img);

    }

    return 0;
}



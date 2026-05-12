#include "camerachooser.h"
#include "layoutwidgets.h"
#include "layoutcontainers.h"
#include "layoutmanager.h"
#include "graphicslayoutcontext.h"

using namespace std;
using namespace mssm;

bool chooseCamera(Graphics& g, FormatInfo& format)
{
    CameraInfo camInfo(g);

    int selectedCamera = 0;
    bool cameraSelected{false};

    {
        GraphicsLayoutContext context(g, FontInfo{FontFace::Roboto, 20});

        std::vector<LayoutPtr> buttons;

        for (int i = 0; i < camInfo.numDevices(); i++) {
            auto devInfo = camInfo.deviceInfo(i);
            LayoutPtr label = LayoutLabel::make(&context, devInfo.name);
            LayoutButtonPtr button = LayoutButton::make(&context, label, devInfo.index, LayoutButton::ButtonType::normal);
            button->setCallback([&cameraSelected, &selectedCamera](int id, bool checked) {
                selectedCamera = id;
                cameraSelected = true;
            });
            buttons.push_back(button);
        }

        auto root = LayoutStacked::make(&context, false, Justify::begin, CrossJustify::center, buttons);

        LayoutManager windowLayout(&context, root);

        while (g.draw() && !cameraSelected) {
            windowLayout.draw(*g.getWindow(), g);

            if (g.onKeyPress(Key::ESC)) {
                return false;
            }
        }
    }

    int selectedMode = 0;
    bool modeSelected{false};
    auto formats = camInfo.formats(selectedCamera);

    {

        GraphicsLayoutContext context(g, FontInfo{FontFace::Roboto, 20});

        std::vector<LayoutPtr> buttons;

        for (int i = 0; i < formats.size(); i++) {
            const auto& format = formats[i];
            LayoutPtr label = LayoutLabel::make(&context, format.display());
            LayoutButtonPtr button = LayoutButton::make(&context, label, format.formatId, LayoutButton::ButtonType::normal);
            button->setCallback([&selectedMode, &modeSelected](int id, bool checked) {
                selectedMode = id;
                modeSelected = true;
            });
            buttons.push_back(button);
        }

        auto root = LayoutStacked::make(&context, false, Justify::begin, CrossJustify::center, buttons);

        LayoutManager windowLayout(&context, root);

        while (g.draw() && !modeSelected) {
            windowLayout.draw(*g.getWindow(), g);

            if (g.onKeyPress(Key::ESC)) {
                return false;
            }
        }
    }

    format = formats[selectedMode];

    return true;
}

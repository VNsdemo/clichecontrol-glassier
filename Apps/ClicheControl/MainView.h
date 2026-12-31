#pragma once

#include <Glassier/UI.h>

#include <string>
#include <utility>
#include <vector>

namespace ClicheControl {

using Glassier::Runtime::State;

struct MainView {
    State<int> section = 0;
    State<bool> onlyAvailable = false;
    State<double> glassAmount = 0.4;
    State<std::string> query{std::string{}};

    Glassier::UI::Element body() {
        using namespace Glassier;
        using namespace Glassier::UI;
        using Components::Shape;
        using Components::ShapeKind;

        // This backdrop follows the GlassScroll example in Glassier's Starter app:
        // high-contrast content behind the native glass controls makes refraction visible.
        std::vector<Element> bands;
        const std::vector<Color> palette{
            {0.08f, 0.24f, 0.52f, 1.0f},
            {0.10f, 0.42f, 0.66f, 1.0f},
            {0.05f, 0.55f, 0.62f, 1.0f},
            {0.30f, 0.34f, 0.68f, 1.0f},
            {0.55f, 0.24f, 0.55f, 1.0f},
            {0.76f, 0.30f, 0.40f, 1.0f},
            {0.88f, 0.47f, 0.25f, 1.0f},
            {0.94f, 0.65f, 0.28f, 1.0f},
        };
        for (std::size_t i = 0; i < 32; ++i) {
            bands.push_back(Shape(ShapeKind::Rectangle, palette[(i / 4) % palette.size()]));
        }

        const auto nav = SegmentedControl(
            {"Clichês", "Pastas", "Movimentações", "Artes"},
            section,
            Components::SegmentedControlMorphology::Navigation);

        const auto actions = HStack(
            Center,
            12,
            ActionButton("Consultar clichês", [this] { section.Set(0); }).ButtonStyle(GlassStyle),
            ActionButton("Movimentações", [this] { section.Set(2); }).ButtonStyle(GlassProminent));

        const auto search = EditedSearchField("Código do item ou COBOL", query).Frame({.width = 420});

        const auto filters = HStack(
            Center,
            12,
            UI::Text("Somente disponíveis"),
            Switch(onlyAvailable));

        const auto glassDemo = VStack(
            Center,
            14,
            actions,
            search,
            nav,
            filters,
            HStack(
                Center,
                10,
                UI::Text("Material"),
                Slider(glassAmount).Frame({.width = 180})),
            UI::Text("Controles nativos do Glassier")
                .Padding(14)
                .Background(Components::GlassBackground()),
            UI::Text("Base de validação visual; os dados e operações ainda não estão conectados."));

        auto workspace = VStack(
            Leading,
            22,
            VStack(
                Leading,
                6,
                UI::Text("PP PRINT", 12),
                UI::Text("Clichê Control", 34),
                UI::Text("Localização e rastreabilidade de clichês", 15)),
            glassDemo)
                .Padding(28)
                .Background(Components::GlassBackground());

        return ZStack(
            {},
            {
                VStack(Runtime::VStackOptions{Center, 0.0}, std::move(bands)),
                HStack(
                    Center,
                    0,
                    Spacer(),
                    std::move(workspace).Frame(760.0, std::nullopt),
                    Spacer())
                    .Padding(36),
            });
    }
};

} // namespace ClicheControl

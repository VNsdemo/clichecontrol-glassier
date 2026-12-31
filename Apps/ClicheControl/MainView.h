#pragma once

#include <Glassier/UI.h>

#include <set>
#include <string>
#include <utility>
#include <vector>

namespace ClicheControl {

struct MainView {
    Glassier::UI::State<std::string> section = std::string("overview");
    Glassier::UI::State<std::string> query = std::string();
    Glassier::UI::State<std::set<std::string>> selectedCliches = std::set<std::string>();
    Glassier::UI::State<std::string> movementCode = std::string();
    Glassier::UI::State<std::string> movementOrder = std::string();
    Glassier::UI::State<std::string> movementFeedback = std::string("Preencha o código do item para registrar uma movimentação demonstrativa.");
    Glassier::UI::State<int> movementType = 1;
    Glassier::UI::State<int> movementCount = 0;
    Glassier::UI::State<bool> sidebarShown = true;
    Glassier::UI::State<bool> compactControls = false;
    Glassier::UI::State<bool> glassControls = true;
    Glassier::UI::State<double> glassAmount = 0.55;
    Glassier::UI::State<int> showcaseTab = 0;

    Glassier::UI::Element body() {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;

        const std::vector<SidebarSection> sections{
            {"OPERAÇÃO", {
                {"overview", "Visão geral", "square.grid.2x2"},
                {"cliches", "Clichês", "square.stack.3d.up"},
                {"folders", "Pastas", "folder"},
                {"movements", "Movimentações", "arrow.left.arrow.right"}
            }},
            {"ADMINISTRAÇÃO", {
                {"artes", "Artes", "paintpalette"},
                {"settings", "Configurações", "slider.horizontal.3"}
            }}
        };

        const std::string title = PageTitle();
        Element page = [&]() -> Element {
            if (*section == "cliches") return ClichesPage();
            if (*section == "folders") return FoldersPage();
            if (*section == "movements") return MovementsPage();
            if (*section == "artes") return ArtworkPage();
            if (*section == "settings") return SettingsPage();
            return DashboardPage();
        }();

        Element foreground = ScrollContainer{{},
            VStack(Leading, 19,
                HStack(Center, 10,
                    VStack(Leading, 4,
                        Text("PP PRINT", 10, HierarchicalLevel::Secondary),
                        Text(title, 28)),
                    Spacer(),
                    Text("AMBIENTE DE DEMONSTRAÇÃO", 10, HierarchicalLevel::Secondary)
                ),
                std::move(page)
            ).Padding(28.0)
        };

        Element detail = ZStack({}, {Backdrop(), std::move(foreground)});

        return NavigationSplitView{
            .sidebar = SidebarList(sections, section),
            .detail = std::move(detail),
            .title = title,
            .actions = {
                ToolbarSymbolItem("magnifyingglass", [*this] { section = "cliches"; }),
                ToolbarSymbolItem("sidebar.left", [*this] { sidebarShown = !*sidebarShown; }),
                ToolbarSymbolItem("gearshape", [*this] { section = "settings"; })
            },
            .sidebarWidth = {.minimum = 188, .ideal = 214, .maximum = 260},
            .sidebarShown = sidebarShown
        };
    }

private:
    static Glassier::UI::TableRow MakeRow(std::vector<std::string> cells, std::string id) {
        Glassier::UI::TableRow row;
        row.id = std::move(id);
        row.cells = std::move(cells);
        return row;
    }

    static Glassier::Color RGB(int r, int g, int b, float a = 1.0f) {
        return {
            static_cast<float>(r) / 255.0f,
            static_cast<float>(g) / 255.0f,
            static_cast<float>(b) / 255.0f,
            a
        };
    }

    std::string PageTitle() const {
        if (*section == "cliches") return "Clichês";
        if (*section == "folders") return "Pastas";
        if (*section == "movements") return "Movimentações";
        if (*section == "artes") return "Artes";
        if (*section == "settings") return "Configurações";
        return "Visão geral";
    }

    Glassier::UI::Element Backdrop() {
        using namespace Glassier::UI;
        using Glassier::Components::Shape;
        using Glassier::Components::ShapeKind;

        // A chromatic backdrop gives Glassier's real glass material something
        // to refract, as in the framework's own LiquidGlassPage example.
        const std::vector<Glassier::Color> palette{
            RGB(24, 70, 112), RGB(35, 116, 143), RGB(74, 73, 145),
            RGB(117, 67, 127), RGB(157, 82, 91), RGB(45, 105, 130),
            RGB(54, 82, 154), RGB(35, 135, 130)
        };
        std::vector<Element> bands;
        for (int i = 0; i < 32; ++i) {
            const std::size_t index = static_cast<std::size_t>((i * 5 + i / 4) % static_cast<int>(palette.size()));
            bands.push_back(Shape(ShapeKind::Rectangle, palette[index]));
        }
        return VStack(Runtime::VStackOptions{Center, 0.0}, std::move(bands));
    }

    Glassier::UI::Element GlassPanel(Glassier::UI::Element content, double inset = 18.0) {
        using namespace Glassier::UI;
        return std::move(content)
            .Padding(inset)
            .Background(Glassier::Components::GlassBackground())
            .Clipped(22.0);
    }

    Glassier::UI::Element Metric(std::string label, std::string value, std::string note) {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;
        return VStack(Leading, 5,
            Text(std::move(label), 10, HierarchicalLevel::Secondary),
            Text(std::move(value), 27),
            Text(std::move(note), 10, HierarchicalLevel::Secondary)
        );
    }

    Glassier::UI::Element DashboardPage() {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;

        auto heroActions = GlassEffectContainer(16.0,
            HStack(Center, 10,
                ActionButton("Consultar clichês", "magnifyingglass"_symbol, [*this] { section = "cliches"; })
                    .ButtonStyle(GlassProminent).ControlSize(Large),
                ActionButton("Registrar movimentação", "arrow.left.arrow.right"_symbol, [*this] { section = "movements"; })
                    .ButtonStyle(GlassStyle).ControlSize(Large)
            )
        );

        auto hero = GlassPanel(
            HStack(Center, 22,
                VStack(Leading, 11,
                    Text("CENTRO DE OPERAÇÕES", 10, HierarchicalLevel::Secondary),
                    Text("Tudo no lugar.\nCada clichê rastreável.", 27),
                    Text("Localização, consulta e movimentação em uma única visão.", 13, HierarchicalLevel::Secondary),
                    std::move(heroActions)
                ),
                VStack(Center, 5,
                    Text("128", 43),
                    Text("CLICHÊS NA AMOSTRA", 9, HierarchicalLevel::Secondary),
                    Text("24 pastas · dados fictícios", 10, HierarchicalLevel::Secondary)
                ).Padding(20.0)
                 .Background(Glassier::Components::GlassBackground())
                 .Clipped(20.0)
            ),
            22.0
        );

        auto metrics = GlassPanel(
            HStack(Top, 20,
                Metric("PASTAS", "24", "na amostra"),
                Divider(),
                Metric("EM MÁQUINA", "08", "exemplo visual"),
                Divider(),
                Metric("RECEBIDOS HOJE", "05", "exemplo visual"),
                Divider(),
                Metric("MOVIMENTAÇÕES", std::to_string(7 + *movementCount), "nesta sessão")
            ),
            18.0
        );

        std::vector<TableRow> recent{
            MakeRow({"09:42", "DEMO-001", "Guardado", "—"}, "movement-1"),
            MakeRow({"09:18", "DEMO-003", "Em máquina", "DEMO-OP-12"}, "movement-2"),
            MakeRow({"Ontem", "DEMO-002", "Recebido", "—"}, "movement-3")
        };

        auto activity = GlassPanel(
            VStack(Leading, 12,
                HStack(Center, 8,
                    Text("Movimentações recentes", 16),
                    Spacer(),
                    Text("AMOSTRA", 9, HierarchicalLevel::Secondary)
                ),
                Table({{"Horário", 72}, {"Código do item", 120}, {"Movimentação", 112}, {"OP", 96}}, std::move(recent))
            ),
            18.0
        );

        auto quick = GlassPanel(
            VStack(Leading, 13,
                Text("Acesso rápido", 16),
                ActionButton("Consultar pastas", "folder"_symbol, [*this] { section = "folders"; }).ButtonStyle(GlassStyle),
                ActionButton("Área de artes", "paintpalette"_symbol, [*this] { section = "artes"; }).ButtonStyle(GlassStyle),
                Divider(),
                Text("Os números e registros desta tela são fictícios. Nenhum dado da PP Print foi consultado ou alterado.", 10, HierarchicalLevel::Secondary)
            ),
            18.0
        );

        return GlassEffectContainer(18.0,
            VStack(Leading, 16,
                std::move(hero),
                std::move(metrics),
                HStack(Top, 14, std::move(activity), std::move(quick))
            )
        );
    }

    Glassier::UI::Element ClichesPage() {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;

        struct DemoItem {
            const char* code;
            const char* cobol;
            const char* description;
            const char* status;
            const char* folder;
        };
        static constexpr DemoItem items[]{
            {"DEMO-001", "DEMO-COBOL-A", "Arte ilustrativa A", "Guardado", "DEMO-P001"},
            {"DEMO-002", "DEMO-COBOL-B", "Arte ilustrativa B", "Em máquina", "DEMO-P002"},
            {"DEMO-003", "DEMO-COBOL-C", "Arte ilustrativa C", "Colado", "DEMO-P001"},
            {"DEMO-004", "DEMO-COBOL-D", "Arte ilustrativa D", "Recebido", "DEMO-P003"},
            {"DEMO-005", "DEMO-COBOL-E", "Arte ilustrativa E", "Descolado", "DEMO-P004"}
        };

        std::vector<TableRow> rows;
        for (const DemoItem& item : items) {
            if (!query->empty() &&
                std::string(item.code).find(*query) == std::string::npos &&
                std::string(item.cobol).find(*query) == std::string::npos &&
                std::string(item.description).find(*query) == std::string::npos) continue;
            rows.push_back(MakeRow({item.code, item.cobol, item.description, item.status, item.folder}, item.code));
        }

        TableOptions options;
        options.selection = selectedCliches;
        options.activate = [selected = selectedCliches](const std::string& id) {
            selected = std::set<std::string>{id};
        };

        const std::string chosen = selectedCliches->empty()
            ? "Selecione um registro para ver seus detalhes."
            : "Registro selecionado: " + *selectedCliches->begin();

        auto search = GlassEffectContainer(14.0,
            HStack(Center, 10,
                EditedSearchField("Código do item ou COBOL", query).Frame({.width = 340}),
                ActionButton("Limpar", [*this] { query = std::string(); selectedCliches = std::set<std::string>(); })
                    .ButtonStyle(GlassStyle)
            )
        );

        return GlassEffectContainer(18.0,
            VStack(Leading, 15,
                std::move(search),
                GlassPanel(VStack(Leading, 10,
                    HStack(Center, 8, Text("Registros de demonstração", 16), Spacer(),
                        Text("5 ITENS", 9, HierarchicalLevel::Secondary)),
                    Table({{"Código do item", 120}, {"COBOL", 120}, {"Descrição", 145}, {"Estado", 95}, {"Pasta", 96}},
                        std::move(rows), std::move(options))
                )),
                GlassPanel(Text(chosen, 12))
            )
        );
    }

    Glassier::UI::Element FoldersPage() {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;

        std::vector<TableRow> rows{
            MakeRow({"DEMO-P001", "03", "Armário A · posição 01", "Disponível"}, "folder-1"),
            MakeRow({"DEMO-P002", "01", "Máquina · setor 02", "Em uso"}, "folder-2"),
            MakeRow({"DEMO-P003", "01", "Recebimento", "Conferência"}, "folder-3"),
            MakeRow({"DEMO-P004", "01", "Armário B · posição 04", "Disponível"}, "folder-4")
        };

        return GlassEffectContainer(18.0,
            VStack(Leading, 15,
                GlassPanel(VStack(Leading, 6,
                    Text("Localização física", 17),
                    Text("Consulta ilustrativa de pastas e clichês associados.", 12, HierarchicalLevel::Secondary)
                )),
                GlassPanel(Table({{"Pasta", 112}, {"Clichês", 72}, {"Localização", 224}, {"Situação", 104}}, std::move(rows)))
            )
        );
    }

    Glassier::UI::Element MovementsPage() {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;

        const std::vector<std::string> types{
            "Recebido", "Guardado", "Colado", "Em máquina", "Descolado", "Outro"
        };

        auto actions = GlassEffectContainer(14.0,
            HStack(Center, 10,
                ActionButton("Registrar demonstração", "checkmark"_symbol, [*this, types] {
                    if (movementCode->empty()) {
                        movementFeedback = "Informe o Código do item.";
                        return;
                    }
                    movementCount += 1;
                    const std::string kind = types.at(static_cast<std::size_t>(*movementType));
                    movementFeedback = kind + " demonstrativo para " + *movementCode +
                        (movementOrder->empty() ? "." : " · OP " + *movementOrder + ".") +
                        " Nenhum dado foi salvo.";
                }).ButtonStyle(GlassProminent),
                ActionButton("Limpar", "xmark"_symbol, [*this] {
                    movementCode = std::string();
                    movementOrder = std::string();
                    movementFeedback = "Formulário limpo.";
                }).ButtonStyle(GlassStyle)
            )
        );

        return GlassEffectContainer(18.0,
            VStack(Leading, 15,
                GlassPanel(VStack(Leading, 14,
                    Text("Nova movimentação", 17),
                    Text("Esta prévia registra apenas o estado visual desta sessão.", 11, HierarchicalLevel::Secondary),
                    TextField("Código do item", movementCode).Frame({.width = 340}),
                    PopUpButton(types, movementType).Frame({.width = 260}),
                    TextField("Número da OP (opcional)", movementOrder).Frame({.width = 340}),
                    std::move(actions),
                    Text(*movementFeedback, 11, HierarchicalLevel::Secondary)
                )),
                GlassPanel(Text("A OP é uma informação associada à movimentação; não existe módulo independente de OP.", 12))
            )
        );
    }

    Glassier::UI::Element ArtworkPage() {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;

        return GlassEffectContainer(18.0,
            VStack(Leading, 15,
                GlassPanel(VStack(Leading, 10,
                    Text("Artes", 18),
                    Text("Área reservada à administração na aplicação definitiva.", 13),
                    Text("Esta demonstração não consulta nem altera arquivos de artes.", 11, HierarchicalLevel::Secondary),
                    ActionButton("Ver controles Liquid Glass", [*this] { section = "settings"; }).ButtonStyle(GlassStyle)
                )),
                GlassPanel(Text("Cadastro, consulta, conferência e histórico serão especificados antes da integração com os arquivos oficiais.", 12))
            )
        );
    }

    Glassier::UI::Element SettingsPage() {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;

        const auto press = [] {};
        const auto tinted = GlassStyle(Glassier::Components::Glass::Regular().Tint(RGB(34, 126, 190)));

        auto iconBar = HStack(Center, 12,
            ActionButton("", "chevron.left"_symbol, press).ButtonBorderShape(Circle).ButtonStyle(GlassStyle),
            Toolbar(
                ToolbarGroup(ActionButton("", "paperclip"_symbol, press), ActionButton("", "location.circle"_symbol, press)),
                ToolbarGroup(ActionButton("", "plus"_symbol, press), ActionButton("", "arrow.uturn.backward"_symbol, press))
            ).ButtonStyle(GlassStyle),
            ActionButton("", "checkmark"_symbol, press).ButtonStyle(GlassProminent)
        ).ImageScale(Large).ControlSize(ExtraLarge);

        auto actionBar = HStack(Center, 10,
            ActionButton("Ação azul", press).ButtonStyle(tinted),
            ActionButton("Continuar", press).ButtonStyle(GlassProminent),
            ActionButton("Cancelar", press).ButtonStyle(GlassStyle)
        ).ControlSize(Large);

        auto switches = HStack(Center, 16,
            Switch(glassControls),
            HStack({}, Slider(glassAmount)).Frame({.width = 210})
        );

        auto chooser = HStack(Center, 10,
            SegmentedControl({"Material", "Controles", "Estados"}, showcaseTab),
            Switch(compactControls)
        );

        return GlassEffectContainer(18.0,
            VStack(Leading, 19,
                GlassPanel(VStack(Leading, 14,
                    Text("Liquid Glass", 18),
                    Text("Controles nativos do Glassier sobre materiais cromáticos, como na demonstração original do framework.", 12, HierarchicalLevel::Secondary),
                    std::move(iconBar),
                    Divider(),
                    std::move(actionBar),
                    std::move(switches),
                    std::move(chooser)
                )),
                GlassPanel(VStack(Leading, 10,
                    Text("Superfície de vidro", 14),
                    Text(*glassControls ? "Material habilitado" : "Material desabilitado", 11, HierarchicalLevel::Secondary),
                    GlassEffectContainer(14.0,
                        *glassControls
                            ? ActionButton("Botão de vidro", press).ButtonStyle(GlassStyle)
                                .ControlSize(*compactControls ? Small : Regular)
                            : ActionButton("Botão simples", press).ButtonStyle(Plain)
                                .ControlSize(*compactControls ? Small : Regular)
                    )
                ))
            )
        );
    }
};

} // namespace ClicheControl

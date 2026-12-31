#pragma once

#include <Glassier/UI.h>

#include <set>
#include <string>
#include <utility>
#include <vector>

namespace ClicheControl {

struct MainView {
    Glassier::UI::State<std::string> section = std::string("overview");
    Glassier::UI::State<std::string> clicheQuery = std::string();
    Glassier::UI::State<std::set<std::string>> selectedCliches = std::set<std::string>();
    Glassier::UI::State<std::string> movementCode = std::string();
    Glassier::UI::State<std::string> movementOrder = std::string();
    Glassier::UI::State<std::string> movementFeedback = std::string(
        "Preencha os dados para validar o formulário.");
    Glassier::UI::State<int> movementType = 0;

    Glassier::UI::Element body() {
        using namespace Glassier::UI;

        const std::vector<SidebarSection> sections{
            {"OPERAÇÃO", {
                {"overview", "Visão geral", "square.grid.2x2"},
                {"cliches", "Clichês", "square.stack.3d.up"},
                {"folders", "Pastas", "folder"},
                {"movements", "Movimentações", "arrow.left.arrow.right"}
            }},
            {"ADMINISTRAÇÃO", {
                {"artes", "Artes", "paintpalette"}
            }}
        };

        const std::string title = PageTitle();
        Element detail = [&]() -> Element {
            if (*section == "cliches") return ClichesPage();
            if (*section == "folders") return FoldersPage();
            if (*section == "movements") return MovementsPage();
            if (*section == "artes") return ArtworkPage();
            return OverviewPage();
        }();

        return NavigationSplitView{
            .sidebar = SidebarList(sections, section),
            .detail = std::move(detail),
            .title = title,
            .actions = {
                ToolbarSymbolItem("magnifyingglass", [*this] {
                    section = "cliches";
                }),
                ToolbarSymbolItem("plus", [*this] {
                    section = "movements";
                })
            }
        };
    }

private:
    std::string PageTitle() const {
        if (*section == "cliches") return "Clichês";
        if (*section == "folders") return "Pastas";
        if (*section == "movements") return "Movimentações";
        if (*section == "artes") return "Artes";
        return "Visão geral";
    }

    Glassier::UI::Element OverviewPage() {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;

        auto quickActions = GlassEffectContainer(12.0,
            HStack(Center, 12,
                ActionButton("Consultar clichês", "magnifyingglass"_symbol,
                    [*this] { section = "cliches"; })
                    .ButtonStyle(GlassStyle),
                ActionButton("Registrar movimentação", "arrow.left.arrow.right"_symbol,
                    [*this] { section = "movements"; })
                    .ButtonStyle(GlassProminent)
            )
        );

        return Page(VStack(Leading, 18,
            Text("Visão geral", 26),
            Text("Consulta e rastreabilidade de clichês e pastas.", 13,
                HierarchicalLevel::Secondary),
            Divider(),
            Text("Ações rápidas", 18),
            std::move(quickActions),
            Divider(),
            Text("Movimentações recentes", 18),
            Table(
                {{"Horário", 90}, {"Código do item", 150},
                 {"Movimentação", 150}, {"OP", 110}},
                std::vector<TableRow>{}
            ),
            Text("O histórico será exibido aqui quando a fonte de dados estiver conectada.",
                12, HierarchicalLevel::Secondary)
        ));
    }

    Glassier::UI::Element ClichesPage() {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;

        TableOptions options;
        options.selection = selectedCliches;
        options.activate = [selected = selectedCliches](const std::string& id) {
            selected = std::set<std::string>{id};
        };

        auto search = HStack(Center, 10,
            EditedSearchField("Código do item ou COBOL", clicheQuery)
                .Frame({.width = 280}),
            ActionButton("Limpar", [*this] {
                clicheQuery = std::string();
                selectedCliches = std::set<std::string>();
            }).ButtonStyle(GlassStyle)
        );

        return Page(VStack(Leading, 16,
            Text("Clichês", 26),
            Text("Pesquise pelo código do item ou pelo código COBOL.", 13,
                HierarchicalLevel::Secondary),
            std::move(search),
            Table(
                {{"Código do item", 155}, {"COBOL", 155},
                 {"Descrição", 220}, {"Pasta", 120}, {"Estado", 120}},
                std::vector<TableRow>{},
                std::move(options)
            ),
            Text("Os registros serão carregados da fonte de dados cadastrada.",
                12, HierarchicalLevel::Secondary)
        ));
    }

    Glassier::UI::Element FoldersPage() {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;

        return Page(VStack(Leading, 16,
            Text("Pastas", 26),
            Text("Consulte a localização física e os clichês associados a cada pasta.",
                13, HierarchicalLevel::Secondary),
            Divider(),
            Table(
                {{"Pasta", 140}, {"Clichês", 100},
                 {"Localização", 220}, {"Situação", 140}},
                std::vector<TableRow>{}
            ),
            Text("As pastas serão exibidas após a conexão com os dados operacionais.",
                12, HierarchicalLevel::Secondary)
        ));
    }

    Glassier::UI::Element MovementsPage() {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;

        const std::vector<std::string> types{
            "Recebido", "Guardado", "Colado", "Em máquina", "Descolado", "Outro"
        };

        auto actions = GlassEffectContainer(12.0,
            HStack(Center, 10,
                ActionButton("Validar formulário", "checkmark"_symbol, [*this] {
                    if (movementCode->empty()) {
                        movementFeedback = "Informe o Código do item.";
                        return;
                    }
                    movementFeedback =
                        "Formulário válido. A gravação será habilitada com a persistência.";
                }).ButtonStyle(GlassProminent),
                ActionButton("Limpar", "xmark"_symbol, [*this] {
                    movementCode = std::string();
                    movementOrder = std::string();
                    movementType = 0;
                    movementFeedback = "Formulário limpo.";
                }).ButtonStyle(GlassStyle)
            )
        );

        return Page(VStack(Leading, 15,
            Text("Movimentações", 26),
            Text("Registre o movimento do clichê e associe a OP quando necessário.",
                13, HierarchicalLevel::Secondary),
            Divider(),
            TextField("Código do item", movementCode)
                .Frame({.width = 320}),
            PopUpButton(types, movementType)
                .Frame({.width = 320}),
            TextField("Número da OP (opcional)", movementOrder)
                .Frame({.width = 320}),
            std::move(actions),
            Text(*movementFeedback, 12, HierarchicalLevel::Secondary),
            Text("Esta versão de interface ainda não grava movimentações.",
                11, HierarchicalLevel::Secondary)
        ));
    }

    Glassier::UI::Element ArtworkPage() {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;

        return Page(VStack(Leading, 16,
            Text("Artes", 26),
            Text("Área administrativa para consulta e conferência de artes.",
                13, HierarchicalLevel::Secondary),
            Divider(),
            Text("O acesso a esta área será restrito ao perfil administrador.",
                13),
            Text("A integração com os arquivos oficiais será definida antes de habilitar alterações.",
                12, HierarchicalLevel::Secondary)
        ));
    }
};

} // namespace ClicheControl

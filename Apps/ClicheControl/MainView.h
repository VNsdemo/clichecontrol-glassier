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
    Glassier::UI::State<std::string> movementFeedback = std::string("Nenhuma movimentação registrada nesta sessão.");
    Glassier::UI::State<int> movementType = 1;
    Glassier::UI::State<int> movementCount = 0;
    Glassier::UI::State<bool> glassPreview = true;
    Glassier::UI::State<bool> sidebarShown = true;
    Glassier::UI::State<bool> compactControls = false;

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
                {"settings", "Configurações", "gearshape"}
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

        Element detail = ScrollContainer{{},
            VStack(Leading, 22,
                VStack(Leading, 5,
                    Text(title, 29),
                    Text("PP PRINT  /  CONTROLE DE CLICHÊS", 11, HierarchicalLevel::Secondary)),
                Text("AMBIENTE DE DEMONSTRAÇÃO  ·  DADOS FICTÍCIOS", 10, HierarchicalLevel::Secondary),
                std::move(page)
            ).Padding(26.0)
        };

        return NavigationSplitView{
            .sidebar = SidebarList(sections, section),
            .detail = std::move(detail),
            .title = title,
            .actions = {
                ToolbarSymbolItem("magnifyingglass", [*this] { section = "cliches"; }),
                ToolbarSymbolItem("gearshape", [*this] { section = "settings"; })
            },
            .sidebarWidth = {.minimum = 190, .ideal = 224, .maximum = 280},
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

    std::string PageTitle() const {
        if (*section == "cliches") return "Clichês";
        if (*section == "folders") return "Pastas";
        if (*section == "movements") return "Movimentações";
        if (*section == "artes") return "Artes";
        if (*section == "settings") return "Configurações";
        return "Visão geral";
    }

    Glassier::UI::Element GlassPanel(std::string title, Glassier::UI::Element content) {
        using namespace Glassier::UI;
        return VStack(Leading, 11,
            Text(std::move(title), 15),
            std::move(content)
        ).Padding(17.0)
         .Background(Glassier::Components::GlassBackground())
         .Clipped(17.0);
    }

    Glassier::UI::Element Metric(std::string label, std::string value, std::string note) {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;
        return VStack(Leading, 7,
            Text(std::move(label), 11, HierarchicalLevel::Secondary),
            Text(std::move(value), 30),
            Text(std::move(note), 11, HierarchicalLevel::Secondary)
        ).Padding(17.0)
         .Background(Glassier::Components::GlassBackground())
         .Clipped(17.0);
    }

    Glassier::UI::Element DashboardPage() {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;

        std::vector<TableRow> recent{
            MakeRow({"09:42", "DEMO-001", "Guardado", "—"}, "movement-1"),
            MakeRow({"09:18", "DEMO-003", "Em máquina", "DEMO-OP-12"}, "movement-2"),
            MakeRow({"Ontem", "DEMO-002", "Recebido", "—"}, "movement-3")
        };

        auto metrics = HStack(Top, 12,
            Metric("CLICHÊS NA AMOSTRA", "128", "Registros ilustrativos"),
            Metric("PASTAS NA AMOSTRA", "24", "Registros ilustrativos"),
            Metric("MOVIMENTAÇÕES", std::to_string(7 + *movementCount), "Inclui esta sessão"),
            Metric("PENDÊNCIAS", "03", "Exemplo visual")
        );

        auto actions = GlassEffectContainer(14.0,
            HStack(Center, 10,
                ActionButton("Consultar clichês", "magnifyingglass"_symbol, [*this] { section = "cliches"; })
                    .ButtonStyle(GlassProminent),
                ActionButton("Nova movimentação", "arrow.left.arrow.right"_symbol, [*this] { section = "movements"; })
                    .ButtonStyle(GlassStyle),
                ActionButton("Consultar pastas", "folder"_symbol, [*this] { section = "folders"; })
                    .ButtonStyle(GlassStyle)
            )
        );

        auto activity = GlassPanel("Atividade recente",
            Table({{"Horário", 75}, {"Código do item", 120}, {"Movimentação", 115}, {"OP", 100}}, std::move(recent))
        );

        auto side = GlassPanel("Acesso rápido",
            VStack(Leading, 12,
                Text("Pesquisa por Código do item ou COBOL", 13),
                EditedSearchField("Pesquisar clichês", query),
                ActionButton("Abrir pesquisa", [*this] { section = "cliches"; })
                    .ButtonStyle(GlassStyle),
                Text("Os registros exibidos são fictícios e servem apenas para demonstrar a interface.", 11, HierarchicalLevel::Secondary)
            )
        );

        return VStack(Leading, 17,
            metrics,
            HStack(Top, 14, std::move(activity), std::move(side)),
            Text("ATALHOS", 11, HierarchicalLevel::Secondary),
            std::move(actions)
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
                std::string(item.description).find(*query) == std::string::npos) {
                continue;
            }
            rows.push_back(MakeRow(
                {item.code, item.cobol, item.description, item.status, item.folder},
                item.code
            ));
        }

        TableOptions options;
        options.selection = selectedCliches;
        options.activate = [selected = selectedCliches](const std::string& id) {
            selected = std::set<std::string>{id};
        };

        const std::string chosen = selectedCliches->empty()
            ? "Nenhum clichê selecionado"
            : "Selecionado: " + *selectedCliches->begin();

        return VStack(Leading, 15,
            HStack(Center, 10,
                EditedSearchField("Pesquisar por código ou COBOL", query).Frame({.width = 340}),
                ActionButton("Limpar", [*this] { query = std::string(); selectedCliches = std::set<std::string>(); })
                    .ButtonStyle(GlassStyle)
            ),
            Text("5 registros fictícios para demonstração. A pesquisa filtra Código do item, COBOL e descrição.", 11, HierarchicalLevel::Secondary),
            Table({{"Código do item", 120}, {"COBOL", 125}, {"Descrição", 150}, {"Estado", 105}, {"Pasta", 100}},
                std::move(rows), std::move(options)),
            GlassPanel("Detalhes da seleção", Text(chosen, 13))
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

        return VStack(Leading, 15,
            Text("Consulta de localização física", 14),
            Text("Identificadores e endereços abaixo são apenas exemplos fictícios.", 11, HierarchicalLevel::Secondary),
            Table({{"Pasta", 120}, {"Clichês", 80}, {"Localização", 230}, {"Situação", 110}}, std::move(rows)),
            GlassPanel("Como funciona",
                Text("A tela definitiva deverá separar localização física, estado operacional e histórico de movimentações.", 13))
        );
    }

    Glassier::UI::Element MovementsPage() {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;

        const std::vector<std::string> types{
            "Recebido", "Guardado", "Colado", "Em máquina", "Descolado", "Outro"
        };

        auto form = GlassPanel("Registrar movimentação demonstrativa",
            VStack(Leading, 13,
                TextField("Código do item", movementCode).Frame({.width = 340}),
                PopUpButton(types, movementType).Frame({.width = 260}),
                TextField("Número da OP (opcional)", movementOrder).Frame({.width = 340}),
                GlassEffectContainer(12.0,
                    HStack(Center, 10,
                        ActionButton("Registrar nesta demonstração", [*this, types] {
                            if (movementCode->empty()) {
                                movementFeedback = "Informe um Código do item para continuar.";
                                return;
                            }
                            movementCount += 1;
                            const std::string kind = types.at(static_cast<std::size_t>(*movementType));
                            movementFeedback = kind + " demonstrativo para " + *movementCode +
                                (movementOrder->empty() ? "." : " · OP " + *movementOrder + ".") +
                                " Nenhum dado foi salvo.";
                        }).ButtonStyle(GlassProminent),
                        ActionButton("Limpar", [*this] {
                            movementCode = std::string();
                            movementOrder = std::string();
                            movementFeedback = "Formulário limpo.";
                        }).ButtonStyle(GlassStyle)
                    )
                ),
                Text(*movementFeedback, 12, HierarchicalLevel::Secondary)
            )
        );

        return VStack(Leading, 15,
            Text("Fluxo de movimentações", 14),
            Text("Tipos conhecidos do processo PP Print. Esta prévia não grava dados.", 11, HierarchicalLevel::Secondary),
            std::move(form),
            GlassPanel("Regras preservadas",
                Text("O número da OP é uma informação opcional da movimentação. Não existe módulo independente de OP.", 13))
        );
    }

    Glassier::UI::Element ArtworkPage() {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;

        return VStack(Leading, 15,
            GlassPanel("Área de artes",
                VStack(Leading, 10,
                    Text("Prévia da área administrativa", 19),
                    Text("O acesso definitivo será restrito ao perfil administrador.", 13),
                    Text("Esta demonstração não consulta nem altera arquivos de artes.", 11, HierarchicalLevel::Secondary),
                    ActionButton("Explorar controles de vidro", [*this] { section = "settings"; })
                        .ButtonStyle(GlassStyle)
                )
            ),
            GlassPanel("Preparação da próxima etapa",
                Text("Cadastro, consulta, conferência e histórico de artes serão especificados antes da implementação.", 13))
        );
    }

    Glassier::UI::Element SettingsPage() {
        using namespace Glassier::UI;
        using Glassier::Components::HierarchicalLevel;

        Element sampleSurface = *glassPreview
            ? Element(Text("Superfície com material Glassier").Padding(20.0).Background(Glassier::Components::GlassBackground()).Clipped(16.0))
            : Element(Text("Prévia sem material de vidro").Padding(20.0)
                .Background(Shape(ShapeKind::RoundedRectangle, Glassier::Color{0.35f, 0.42f, 0.55f, 0.22f}, 16.0)));

        return VStack(Leading, 17,
            GlassPanel("Aparência e materiais",
                VStack(Leading, 13,
                    HStack(Center, 12, Text("Material Liquid Glass", 13), Switch(glassPreview)),
                    HStack(Center, 12, Text("Controles compactos (prévia)", 13), Switch(compactControls)),
                    std::move(sampleSurface)
                )
            ),
            GlassPanel("Controles nativos",
                GlassEffectContainer(14.0,
                    HStack(Center, 12,
                        ActionButton("Glass", [] {}).ButtonStyle(GlassStyle),
                        ActionButton("Glass Prominent", [] {}).ButtonStyle(GlassProminent),
                        ActionButton("Ação simples", [] {})
                    ).ControlSize(*compactControls ? Small : Regular)
                )
            ),
            Text("A prévia demonstra materiais e controles do Glassier. A aparência global da janela continua seguindo a configuração do sistema.", 11, HierarchicalLevel::Secondary)
        );
    }
};

} // namespace ClicheControl

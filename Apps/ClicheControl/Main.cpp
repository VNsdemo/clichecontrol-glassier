#include "MainView.h"

#include <GlassierApp/ViewWindow.h>

int main(int argc, char** argv) {
    return Glassier::App::RunView(
        argc,
        argv,
        {.body = {1280, 820}, .program = "Cliche Control"},
        ClicheControl::MainView{});
}

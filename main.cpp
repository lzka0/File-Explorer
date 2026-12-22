#include <ftxui/screen/screen.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include "File.h"

using namespace ftxui;

int main() {

    FileExplo File(current_path());

    InputOption opt;
    opt.multiline = false;

    std::string name;

    auto screen = ScreenInteractive::TerminalOutput();
    int selected = 0;
    Component menu = Menu(&File.show_contents(), &selected);
    Component go_back = Button("Go to parent directory", [&] {
        File.go_parent();
    });
    Component go_to_selected = Button("Go to selected directory" , [&] {
        File.go_into(selected);
    });
    Component name_field = Input(&name, "Enter File To Be Created", opt);
    Component create_file = Button("Create File", [&] {
        File.create_file(name);
    });
    Component delete_file = Button("Delete File", [&] {
        File.delete_file(name);
    });
    Component exit = Button("Exit", screen.ExitLoopClosure());
    Component layout = Container::Vertical({menu, name_field, create_file,
        delete_file, go_back, go_to_selected, exit});



    Component ui = Renderer(layout, [&] {
        std::string title = "File Viewer";
        return vbox({
            text("File Explorer") | color(Color::Green) | bold,
            text(File.currentPath()) | bold | borderLight,
            menu->Render() | vscroll_indicator | frame | size(HEIGHT, LESS_THAN, 8),
            separator(),
            name_field->Render(),
            create_file->Render(),
            delete_file->Render(),
            go_back->Render(),
            go_to_selected->Render(),
            exit->Render()
    }) | borderLight | bold; });
    screen.Loop(ui);

    return 0;
}
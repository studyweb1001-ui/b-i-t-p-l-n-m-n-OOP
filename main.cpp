#include "SchoolManager.h"
#include "MenuUI.h"

int main() {
    SchoolManager manager;
    MenuUI ui(manager);
    ui.run();
    return 0;
}
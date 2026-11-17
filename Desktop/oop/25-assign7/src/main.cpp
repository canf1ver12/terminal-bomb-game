#include "view.h"
#include "controller.h"

int main(){
    View view;
    Controller controller(view);
    controller.run();
}

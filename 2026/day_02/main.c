#include <stdio.h>
#include <string.h>

char* layout = "roygbv";
char* input = "ryvgrvvyoovvoyygyrvogorovroogoyoryyyrgvovrvoyovgovovorygvggooogrryvygrvggrgroyvvgvoyororooyroorroygvvrrryyyvgvvooyvvyvgrgogoorrvvgvyvooyvgrvovoygrryroovoogvrgyyogrryyyoovvoyyyyyvyovvooyvvoyggyoooryyryoyoyryygrovoovrooyrgogorovvrovgrvyoorvoyyovyoyroorrrvgvogyyoovoovgryrgoogovrgvoyvvoorvoovvrgyroogrovoyooyvrvgryorgyoogyvgrryggrggrvovovvroygovgyvororvgrgyroorvgvyrgvoorryroyoygovovygoorryyoooggoooyoygvgvrgooovoyovoryvrorrorgygyrgogyrgggyyooovvygoyogvvoogrgoorrovvovovggvroyrvgvvvooyvovrooyroorvyyyyoygoyooogyogvvoygyrvrrroyrvoooooryovvyryovoyvgvrroooyvvvgyrgoooyooogrrorvroyyvroyvogvyvyorovooyroyrogoooryryyrrogogrgorrgrovyoyovvvvygovovovvrogggvvovrogoyvvorooyyryvoyvvrgooyvvvygrvrggvrorogvvovoorvyyvoogrgoroorvoorgvyryorvgggvyyogogyooovgrvvoovyyrrryryyroovyryvryovrgrorvrvvogoovoryoyoyrvvoorgyogvvvgogyrrvgrrvoogyrgggorvoorovrvyovyroroyoygyoyroyovyyvogoyygryvorgroyyygryvryrgrygvggvggryyyoovvyovyyygyorvvyyyorvgrrvrvyrvooooryooooogogvyrgvvggyrogovorryvvoyoorrvryyyrooroooogrogryvvvgggr";

int find_color_val(char color) {
    for(int i=0;i<sizeof(layout);i++) {
        if (layout[i] == color) {
            return i;
        }
    }
    return -1;
}

int main() {
    int steps = 0;
    int idx = 0; //input idx
    int layout_idx = 0; //layout idx

    // roygbv
    while(idx < strlen(input)) {
        int val = find_color_val(input[idx]);
        if (val == -1) break; //invalid input

        int color_val = find_color_val(layout[layout_idx]);
        if (val <= color_val) {
            steps += val-color_val+6;
        }else {
            steps += val-color_val;
        }

        idx++;
        layout_idx = val; //move layout to last
    }

    printf("steps: %d\n", steps);
    return 0;
}
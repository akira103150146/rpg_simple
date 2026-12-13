#include "tui.h"
enum CharacterState {
    NORMAL,
    DEFENSING,  
};
typedef struct {
    char name[32];
    int hp;
    int max_hp; // snake case
    int atk;
    int position_x;
    int position_y;
    CharacterState state;  
} Character ;

enum Action { 
    ATTACK = 1,
    DEFENSE = 2,
    POTION = 3,
    ERROR = -1
};


void clear_area(int x, int y, int width) {
    tui_move(x, y);
    for(int i = 0;i < width; i++) printf(" ");
}

Action get_choice() {
    int c = 0;
    clear_area(4, 21, 40);
    tui_move(4, 21);
    tui_color(224, 175, 104);
    printf("請選擇行動> ");
    tui_reset();
    tui_show_cursor();
    tui_flush();

    if (scanf("%d", &c) != 1) {
        c = -1; // error
    }
    while (getchar() != '\n'); // 等按  enter
    tui_hide_cursor();
    return (Action)c;
}

void draw_layout() {
    tui_clear();
    tui_color(122, 162, 247);
    tui_box(2, 2, 48, 11);
    tui_box(2, 13, 48, 4);
    tui_box(2, 17, 48, 6);

    tui_color(255, 255, 255);
    tui_move(4, 3); printf("STAGE 1 - 森林史萊姆");
    tui_move(4, 20); printf("[1] 攻擊 [2] 防禦 [3] 喝藥水");
    tui_reset();
    tui_flush();
}

// 繪製史萊姆
void draw_slime(void) {
    int x = 18;
    tui_color(115, 218, 202); // 史萊姆青綠色
    tui_move(x, 6);  printf("    _____    ");
    tui_move(x, 7);  printf("  /       \\  ");
    tui_move(x, 8);  printf(" |  ●   ●  | ");
    tui_move(x, 9);  printf(" |   ───   | ");
    tui_move(x, 10); printf("  \\_______/  ");
    tui_reset();
    tui_flush();
}

// 繪製高精細度哥布林
void draw_goblin(void) {
    int x = 12;
    int y = 3;

    // 頭部與尖耳
    tui_color(120, 175, 85); // 哥布林草綠色
    tui_move(x, y + 0);  printf("          .------.             ");
    tui_move(x, y + 1);  printf("   |\\    /        \\    /|      ");
    tui_move(x, y + 2);  printf("   | \\  /  \\    /  \\  / |      ");

    // 眼睛（紅色）
    tui_move(x, y + 3);  printf("   \\  \\|  ");
    tui_color(255, 80, 80);  printf("(o)  (o)");
    tui_color(120, 175, 85); printf("  |/  /      ");

    tui_move(x, y + 4);  printf("    \\__\\     /\\     /__/       ");

    // 尖牙（白色）與匕首尖端（銀色）
    tui_move(x, y + 5);  printf("        \\  ");
    tui_color(235, 235, 235); printf("\\vvvv/");
    tui_color(120, 175, 85);  printf("  /       ");
    tui_color(190, 195, 205); printf("/\\  ");

    tui_move(x, y + 6);
    tui_color(120, 175, 85);  printf("         '--------'       ");
    tui_color(190, 195, 205); printf("/ /  ");

    // 身體（棕色皮甲）與手臂、匕首
    tui_move(x, y + 7);
    tui_color(150, 100, 60);  printf("      ____/  \\/  \\____   ");
    tui_color(190, 195, 205); printf("/ /   ");

    tui_move(x, y + 8);
    tui_color(150, 100, 60);  printf("     /   /   ||   \\   \\ ");
    tui_color(190, 195, 205); printf("/ /    ");

    tui_move(x, y + 9);
    tui_color(150, 100, 60);  printf("    /   /|   ||   |\\   ");
    tui_color(190, 195, 205); printf("V /     ");

    tui_move(x, y + 10);
    tui_color(120, 175, 85);  printf("   |   | ");
    tui_color(150, 100, 60);  printf("|___||___| ");
    tui_color(120, 175, 85);  printf("|   ");
    tui_color(190, 195, 205); printf("X      ");

    tui_move(x, y + 11);
    tui_color(120, 175, 85);  printf("    \\_/  ");
    tui_color(150, 100, 60);  printf("|   /\\   |  ");
    tui_color(120, 175, 85);  printf("\\_/ ");
    tui_color(190, 195, 205); printf("\\     ");

    // 雙腿與雙腳
    tui_color(120, 175, 85);
    tui_move(x, y + 12); printf("         |  |  |  |            ");
    tui_move(x, y + 13); printf("         |__|  |__|            ");
    tui_move(x, y + 14); printf("        (___)  (___)           ");

    tui_reset();
    tui_flush();
}

// 繪製動態變色血條
void draw_hp_bar(int x, int y, int hp, int max_hp, int len) {
    if (hp < 0) hp = 0;
    int filled = (hp * len) / max_hp; // 注意：先乘再除避免整數除法歸零
    double ratio = (double)hp / max_hp;

    tui_move(x, y);
    if (ratio > 0.5)       tui_color(158, 206, 106); // 健康：綠
    else if (ratio > 0.25) tui_color(224, 175, 104); // 警告：黃
    else                   tui_color(247, 118, 142); // 危險：紅

    printf("HP [");
    for (int i = 0; i < len; i++) {
        printf(i < filled ? "█" : "░");
    }
    printf("] %3d/%3d", hp, max_hp);
    tui_reset();
    tui_flush();
}

// 血條減少動畫：從 from 一格一格扣到 to
void animate_hp_bar(int x, int y, int from, int to, int max_hp, int len) {
    if (to < 0) to = 0;
    if (from == to) return;              // 沒變化就不用播
    int step = (from > to) ? -1 : 1;     // 扣血往下、補血往上
    for (int hp = from; hp != to; hp += step) {
        draw_hp_bar(x, y, hp, max_hp, len);
        SLEEP_MS(20);                    // 每一幀停 20 毫秒，數字越大越慢
    }
    draw_hp_bar(x, y, to, max_hp, len);  // 最後畫出正確的值
}

void player_attack(Character &player, Character &monster) {
        
        Action act = get_choice();

        switch (act) {
            case ATTACK:
                monster.hp -= player.atk;
            break;
            case DEFENSE:
                player.state = DEFENSING;
            break;
            case POTION:
                player.hp = player.hp + 40 < player.max_hp ? player.hp + 40 : player.max_hp;
            break;
            case ERROR:
                //todo:error
            break;
        }

}

void monster_attack(Character &player,Character &monster) {
    int damage = monster.atk;
    if (player.state == DEFENSING) {
        damage *= 0.5;
    }
    player.hp -= damage;
}

int main() {
    Character player = {"勇者", 100, 100, 20, 3, 3};
    Character slime = {"森林史萊姆", 100, 100, 20, 18, 18};

    tui_init();
    tui_hide_cursor();

    draw_layout();
    draw_slime();
    
    bool is_player_turn = true; // 玩家先攻
    draw_hp_bar(4, 4, slime.hp, slime.max_hp, 20);    // 史萊姆血條
    draw_hp_bar(4, 18, player.hp, player.max_hp, 16); // 玩家血條

    while(player.hp > 0 && slime.hp > 0) {
        // 先記住這回合開始前的血量
        int old_slime_hp = slime.hp;
        int old_player_hp = player.hp;

        // 判斷 是否是玩家回合 或者是怪物回合
        if(is_player_turn) {
            player_attack(player, slime);
            is_player_turn = false; 
        }
        else {
            monster_attack(player, slime);
            is_player_turn = true;
        }
        // 播放血條變化動畫（舊血量 → 新血量）
        animate_hp_bar(4, 4, old_slime_hp, slime.hp, slime.max_hp, 20);
        animate_hp_bar(4, 18, old_player_hp, player.hp, player.max_hp, 16);
        //judge();
        SLEEP_MS(1000);
    }


    tui_show_cursor();
    tui_move(1, 24);

    return 0;
}
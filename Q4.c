#include <stdio.h>
#include <string.h>

struct Book {
    int id;
    int pop;
    int recent;
};

int main() {
    int cap, Q;
    scanf("%d %d", &cap, &Q);

    struct Book shelf[cap];
    int count = 0;
    int timer = 1;

    for(int i=0; i<cap; i++) {
        shelf[i].id = -1;
    }

    while(Q--) {
        char op[10];
        scanf("%s", op);

        if(strcmp(op, "ADD") == 0) {
            int x, y;
            scanf("%d %d", &x, &y);

            int found = -1;
            for(int i=0; i<count; i++) {
                if(shelf[i].id == x) {
                    found = i;
                    break;
                }
            }

            if(found != -1) {
                shelf[found].pop = y;
                shelf[found].recent = timer++;
                continue;
            }

            if(count < cap) {
                shelf[count].id = x;
                shelf[count].pop = y;
                shelf[count].recent = timer++;
                count++;
            }
            else {
                int minIdx = 0;
                for(int i=1; i<cap; i++) {
                    if(shelf[i].recent < shelf[minIdx].recent) {
                        minIdx = i;
                    }
                }
                shelf[minIdx].id = x;
                shelf[minIdx].pop = y;
                shelf[minIdx].recent = timer++;
            }
        }

        else if(strcmp(op, "ACCESS") == 0) {
            int x;
            scanf("%d", &x);

            int found = -1;
            for(int i=0; i<count; i++) {
                if(shelf[i].id == x) {
                    found = i;
                    break;
                }
            }

            if(found != -1) {
                shelf[found].recent = timer++;
                printf("%d\n", shelf[found].pop);
            }
            else {
                printf("-1\n");
            }
        }
    }

    return 0;
}

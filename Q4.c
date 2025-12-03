#include <stdio.h>
#include <string.h>
struct Book {
    int id;
    int popularity;
};
int main() {
    int capacity, Q;
    printf("Enter capacity and number of queries: ");
    scanf("%d %d", &capacity, &Q);
    struct Book shelf[100];  
    int count = 0;
    while (Q--) {
        char op[10];
        printf("\nEnter operation (ADD / AC): ");
        scanf("%s", op);
        if (strcmp(op, "ADD") == 0 || strcmp(op, "AD") == 0) {
            int x, y, i;
            printf("Enter ID and popularity: ");
            scanf("%d %d", &x, &y);
            int found = -1;
            for (i = 0; i < count; i++) {
                if (shelf[i].id == x) {
                    found = i;
                    break;
                }
            }
            if (found != -1) {
                shelf[found].popularity = y;
            } 
            else {
                if (count < capacity) {
                    shelf[count].id = x;
                    shelf[count].popularity = y;
                    count++;
                } 
                else {
                    int lru = 0;
                    for (i = 1; i < count; i++) {
                        if (shelf[i].popularity < shelf[lru].popularity) {
                            lru = i;
                        }
                    }
                    shelf[lru].id = x;
                    shelf[lru].popularity = y;
                }
            }
        }
        else if (strcmp(op, "AC") == 0) {
            int x, i;
            printf("Enter ID to access: ");
            scanf("%d", &x);
            int found = -1;
            for (i = 0; i < count; i++) {
                if (shelf[i].id == x) {
                    found = i;
                    break;
                }
            }
            if (found == -1) {
                printf("Output: -1\n");
            } 
            else {
                printf("Output: %d\n", shelf[found].popularity);
                shelf[found].popularity++;
            }
        }
    }
    printf("\nProgram finished.\n");
    system("pause");  
    return 0;
}


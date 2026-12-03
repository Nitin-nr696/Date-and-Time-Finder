#include <stdio.h>

int isLeapYear(int y)
{
    return (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
}

long countDays(int d, int m, int y)
{
    int mdays[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    long total = 0;

    for (int i = 1; i < y; i++) {
        total += isLeapYear(i) ? 366 : 365;
    }

    for (int i = 1; i < m; i++) {
        total += (i == 2 && isLeapYear(y)) ? 29 : mdays[i];
    }

    return total + d;
}

int main()
{
    int choice;

    do {
        printf("\n--- Date and Time Finder ---\n");
        printf("1. Days Between Two Dates\n");
        printf("2. Time Difference\n");
        printf("3. 12-Hour to 24-Hour Converter\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                int d1, m1, y1, d2, m2, y2;
                int mdays[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

                printf("Enter first date (DD MM YYYY): ");
                scanf("%d %d %d", &d1, &m1, &y1);

                printf("Enter second date (DD MM YYYY): ");
                scanf("%d %d %d", &d2, &m2, &y2);

                if (y1 < 1 || y2 < 1 || m1 < 1 || m1 > 12 || m2 < 1 || m2 > 12) {
                    printf("Invalid date!\n");
                } else {
                    int max1 = (m1 == 2 && isLeapYear(y1)) ? 29 : mdays[m1];
                    int max2 = (m2 == 2 && isLeapYear(y2)) ? 29 : mdays[m2];

                    if (d1 < 1 || d1 > max1 || d2 < 1 || d2 > max2) {
                        printf("Invalid date!\n");
                    } else {
                        long gap = countDays(d2, m2, y2) - countDays(d1, m1, y1);
                        if (gap < 0) {
                            gap = -gap;
                        }
                        printf("Gap: %ld days\n", gap);
                    }
                }
                break;
            }

            case 2: {
                int h1, m1, h2, m2;

                printf("Enter start time (HH MM): ");
                scanf("%d %d", &h1, &m1);

                printf("Enter end time (HH MM): ");
                scanf("%d %d", &h2, &m2);

                if (h1 < 0 || h1 > 23 || h2 < 0 || h2 > 23 ||
                    m1 < 0 || m1 > 59 || m2 < 0 || m2 > 59) {
                    printf("Invalid time!\n");
                } else {
                    int t1 = h1 * 60 + m1;
                    int t2 = h2 * 60 + m2;
                    int diff = (t2 >= t1) ? (t2 - t1) : (t2 + 1440 - t1);

                    printf("Difference: %d hours and %d minutes\n", diff / 60, diff % 60);
                }
                break;
            }

            case 3: {
                int h, m;
                char ap;

                printf("Enter hour and minute (HH MM): ");
                scanf("%d %d", &h, &m);

                printf("Enter A for AM or P for PM: ");
                scanf(" %c", &ap);

                if (h < 1 || h > 12 || m < 0 || m > 59) {
                    printf("Invalid time!\n");
                } else if (ap == 'A' || ap == 'a') {
                    if (h == 12) {
                        h = 0;
                    }
                    printf("24-Hour time: %02d:%02d\n", h, m);
                } else if (ap == 'P' || ap == 'p') {
                    if (h != 12) {
                        h += 12;
                    }
                    printf("24-Hour time: %02d:%02d\n", h, m);
                } else {
                    printf("Wrong choice for AM/PM.\n");
                }
                break;
            }

            case 4:
                printf("Bye!\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 4);

    return 0;
}

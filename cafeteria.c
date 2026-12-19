
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SLOT_COUNT 22
#define OPEN_MIN 480
#define CLOSE_MIN 1110

typedef struct {
    int hour;
    int minute;
    int seats;
    int totalWaiting;
    int singleWaiting;
    int setWaiting;
} TimeSlot;

TimeSlot data[SLOT_COUNT];

// 난수 생성
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// 점심 혼잡 시간 확인
int is_peak(int hour, int minute) {
    int time = hour * 60 + minute;
    return time >= 690 && time <= 780;
}

// 시간대별 가상 데이터 생성
void generate_data() {
    int i;

    for (i = 0; i < SLOT_COUNT; i++) {
        int totalMinutes = OPEN_MIN + i * 30;

        data[i].hour = totalMinutes / 60;
        data[i].minute = totalMinutes % 60;

        if (is_peak(data[i].hour, data[i].minute)) {
            data[i].seats = rand_range(0, 50);
            data[i].totalWaiting = rand_range(50, 150);
        } else {
            data[i].seats = rand_range(50, 215);
            data[i].totalWaiting = rand_range(0, 30);
        }

        int singlePercent = rand_range(35, 65);

        data[i].singleWaiting =
            data[i].totalWaiting * singlePercent / 100;

        data[i].setWaiting =
            data[i].totalWaiting - data[i].singleWaiting;
    }
}

// 운영시간 확인
int is_operating(int hour, int minute) {
    int time = hour * 60 + minute;
    return time >= OPEN_MIN && time < CLOSE_MIN;
}

// 입력 시간에 해당하는 데이터 찾기
int find_slot(int hour, int minute) {
    int time = hour * 60 + minute;
    int index = (time - OPEN_MIN) / 30;

    if (index < 0 || index >= SLOT_COUNT) {
        return -1;
    }

    return index;
}

// 혼잡도 판정
void show_congestion(int waiting) {
    if (waiting <= 10) {
        printf("여유");
    } else if (waiting <= 30) {
        printf("보통");
    } else if (waiting <= 60) {
        printf("혼잡");
    } else {
        printf("매우 혼잡");
    }
}

// 예상 대기시간 계산
int calculate_wait(int seats, int waiting) {
    int difference = waiting - seats;

    if (seats > waiting) {
        return 0;
    }

    if (seats == waiting) {
        return 0;
    }

    if (difference >= 9) {
        return -1;
    }

    return difference * 7;
}

// 방문 시간 입력
void input_time(int *hour, int *minute) {
    int ampm, h, m;

    while (1) {
        printf("\n오전은 1, 오후는 2를 입력하세요: ");

        if (scanf("%d", &ampm) != 1) {
            printf("잘못된 입력입니다.\n");
            exit(1);
        }

        if (ampm == 1 || ampm == 2) {
            break;
        }

        printf("1 또는 2를 입력하세요.\n");
    }

    while (1) {
        printf("시간을 입력하세요 (1~12): ");

        if (scanf("%d", &h) != 1) {
            printf("잘못된 입력입니다.\n");
            exit(1);
        }

        if (h >= 1 && h <= 12) {
            break;
        }

        printf("1~12 사이의 숫자를 입력하세요.\n");
    }

    while (1) {
        printf("분을 입력하세요 (0~59): ");

        if (scanf("%d", &m) != 1) {
            printf("잘못된 입력입니다.\n");
            exit(1);
        }

        if (m >= 0 && m <= 59) {
            break;
        }

        printf("0~59 사이의 숫자를 입력하세요.\n");
    }

    if (ampm == 1) {
        *hour = (h == 12) ? 0 : h;
    } else {
        *hour = (h == 12) ? 12 : h + 12;
    }

    *minute = m;
}

// 방문 시간 대기시간 예측
void predict_time() {
    int hour, minute;
    int index;
    int waitTime;

    printf("\n===== 방문 시간 대기시간 예측 =====\n");

    input_time(&hour, &minute);

    if (!is_operating(hour, minute)) {
        printf("\n운영시간이 아닙니다.\n");
        printf("운영시간: 08:00 ~ 18:30\n");
        return;
    }

    index = find_slot(hour, minute);

    if (index == -1) {
        printf("해당 시간의 데이터가 없습니다.\n");
        return;
    }

    printf("\n입력 시간: %02d:%02d\n", hour, minute);
    printf("적용 데이터: %02d:%02d\n",
           data[index].hour, data[index].minute);

    printf("\n[전체 대기 현황]\n");
    printf("잔여 좌석: %d석\n", data[index].seats);
    printf("전체 대기 인원: %d명\n",
           data[index].totalWaiting);

    waitTime = calculate_wait(
        data[index].seats,
        data[index].totalWaiting
    );

    printf("\n[예상 대기시간]\n");

    if (data[index].seats > data[index].totalWaiting) {
        printf("바로 이용할 수 있습니다!\n");
    } else if (data[index].seats == data[index].totalWaiting) {
        printf("지금 바로 방문하는 것을 추천합니다.\n");
    } else if (waitTime == -1) {
        printf("1시간 이상 걸릴 것 같습니다.\n");
        printf("다음에 방문하는 것은 어떨까요?\n");
    } else {
        printf("예상 대기시간은 %d분입니다.\n", waitTime);
    }

    printf("\n[일품 대기 현황]\n");
    printf("대기 인원: %d명\n", data[index].singleWaiting);
    printf("혼잡도: ");
    show_congestion(data[index].singleWaiting);
    printf("\n");

    printf("\n[정식 대기 현황]\n");
    printf("대기 인원: %d명\n", data[index].setWaiting);
    printf("혼잡도: ");
    show_congestion(data[index].setWaiting);
    printf("\n");
}

// 별표 그래프 출력
void print_bar(int waiting) {
    int i;
    int count = waiting / 3;

    if (count > 50) {
        count = 50;
    }

    for (i = 0; i < count; i++) {
        printf("*");
    }

    printf(" (%d명)", waiting);
}

// 시간대별 혼잡도 분석
void analyze_congestion() {
    int i;
    int morningSum = 0, lunchSum = 0, eveningSum = 0;
    int morningCount = 0, lunchCount = 0, eveningCount = 0;
    int totalSum = 0;
    int minWaiting = 999;
    int minIndex = 0;

    printf("\n===== 시간대별 혼잡도 분석 =====\n");
    printf("\n[시간대별 대기 인원]\n");

    for (i = 0; i < SLOT_COUNT; i++) {
        int hour = data[i].hour;
        int minute = data[i].minute;

        if (hour * 60 + minute >= CLOSE_MIN) {
            continue;
        }

        printf("\n%02d:%02d | 전체: ", hour, minute);
        print_bar(data[i].totalWaiting);

        printf("\n       일품: ");
        print_bar(data[i].singleWaiting);

        printf("\n       정식: ");
        print_bar(data[i].setWaiting);

        printf("\n");

        totalSum += data[i].totalWaiting;

        if (data[i].totalWaiting < minWaiting) {
            minWaiting = data[i].totalWaiting;
            minIndex = i;
        }

        if (hour < 11) {
            morningSum += data[i].totalWaiting;
            morningCount++;
        } else if (hour < 17) {
            lunchSum += data[i].totalWaiting;
            lunchCount++;
        } else {
            eveningSum += data[i].totalWaiting;
            eveningCount++;
        }
    }

    printf("\n[시간대별 평균 대기 인원]\n");

    if (morningCount > 0) {
        printf("아침 평균: %.1f명\n",
               (double)morningSum / morningCount);
    }

    if (lunchCount > 0) {
        printf("점심 평균: %.1f명\n",
               (double)lunchSum / lunchCount);
    }

    if (eveningCount > 0) {
        printf("저녁 평균: %.1f명\n",
               (double)eveningSum / eveningCount);
    }

    printf("\n[가장 한산한 시간 추천]\n");
    printf("%02d:%02d 시간대가 가장 한산합니다.\n",
           data[minIndex].hour,
           data[minIndex].minute);

    printf("평균 대기 인원: %d명\n", minWaiting);

    printf("\n전체 시간대 평균 대기 인원: %.1f명\n",
           (double)totalSum /
           (morningCount + lunchCount + eveningCount));
}

// 오늘의 메뉴 확인
void show_menu() {
    FILE *fp;
    char line[256];
    int section = 0;
    int singleFound = 0;
    int setFound = 0;

    fp = fopen("menu.txt", "r");

    if (fp == NULL) {
        printf("\nmenu.txt 파일을 찾을 수 없습니다.\n");
        printf("프로그램과 같은 폴더에 menu.txt를 만들어 주세요.\n");
        return;
    }

    printf("\n===== 오늘의 학식 메뉴 =====\n");

    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';

        if (strcmp(line, "[일품]") == 0) {
            section = 1;
            printf("\n[일품]\n");
            continue;
        }

        if (strcmp(line, "[정식]") == 0) {
            section = 2;
            printf("\n[정식]\n");
            continue;
        }

        if (strlen(line) == 0) {
            continue;
        }

        if (section == 1) {
            printf("- %s\n", line);
            singleFound = 1;
        } else if (section == 2) {
            printf("- %s\n", line);
            setFound = 1;
        }
    }

    if (!singleFound) {
        printf("일품 메뉴가 등록되지 않았습니다.\n");
    }

    if (!setFound) {
        printf("정식 메뉴가 등록되지 않았습니다.\n");
    }

    fclose(fp);
}

// 메인 함수
int main() {
    int choice;

    srand((unsigned int)time(NULL));

    generate_data();

    while (1) {
        printf("\n====================================\n");
        printf(" 금정회관 학식 대기시간 예측 시스템\n");
        printf("====================================\n");
        printf("1. 방문 시간 대기시간 예측\n");
        printf("2. 시간대별 혼잡도 분석 및 추천\n");
        printf("3. 오늘의 일품·정식 메뉴 확인\n");
        printf("0. 종료\n");
        printf("====================================\n");
        printf("메뉴를 선택하세요: ");

        if (scanf("%d", &choice) != 1) {
            printf("잘못된 입력입니다. 프로그램을 종료합니다.\n");
            break;
        }

        switch (choice) {
            case 1:
                predict_time();
                break;

            case 2:
                analyze_congestion();
                break;

            case 3:
                show_menu();
                break;

            case 0:
                printf("프로그램을 종료합니다.\n");
                return 0;

            default:
                printf("잘못된 메뉴 선택입니다.\n");
        }
    }

    return 0;
}

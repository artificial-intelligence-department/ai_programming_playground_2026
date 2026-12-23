#include <cstdio>
using namespace std;

int main()
{
    int h, y, m;
    if(scanf("%x %d %d", &h, &y, &m) != 3)
    {
        printf("Input error");
        return 1;
    }

    if(m < 1 || m > 12)
    {
        printf("Input error");
        return 1;
    }

    if(y < 2000 || y > 2300)
    {
        printf("Input error");
        return 1;
    }

    int made_y = 2000 + ((h >> 16) & 255);
    int made_m = (h >> 8) & 255;

    if(made_m < 1 || made_m > 12)
    {
        printf("Input error");
        return 1;
    }

    int ms_term = h & 255;

    int m_end = made_m + ms_term;
    int y_end = made_y;
    if(m_end > 12)
    {
        y_end = y_end + m_end / 12;
        m_end = m_end % 12;
    }

    printf("%02d.%d\n", made_m, made_y);
    printf("%02d.%d\n", m_end, y_end);

    if(y < y_end)
    {
        printf("%s\n", "OK");
    }
    else if(y == y_end && m <= m_end)
    {
        printf("%s\n", "OK");
    }
    else
    {
        printf("%s\n", "EXPIRED");
    }

    switch(made_m)
    {
        case 12:
        case 1:
        case 2:
            printf("%s\n", "WINTER");
            break;
        case 3:
        case 4:
        case 5:
            printf("%s\n", "SPRING");
            break;
        case 6:
        case 7:
        case 8:
            printf("%s\n", "SUMMER");
            break;   
        case 9:
        case 10:
        case 11:
            printf("%s\n", "AUTUMN");
            break;    
    }

    return 0;
}
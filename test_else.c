int main()
{
    int x;
    int y;
    bool flag;
    bool done;

    x = 12;                    
    y = 3 * 4 + 7 - 2;        

    flag = true;
    done = false;

    if (x > y) {
        x = x - 5;
        flag = false;
    } else {
        y = y + 1;             
        flag = true;
    }

    while (x > 0) {
        x = x - 1;
        if (x < 4) {
            done = true;
        }
    }

    return x + y;
}
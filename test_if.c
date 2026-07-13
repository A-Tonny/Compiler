int main()
{
    int x;
    bool flag;
    bool condition;
    x = 10;
    flag = true;
    condition = false;
    if (x > 5) {
        x = x - 3;
    } else {
        x = x + 2;
    }
    while (x > 0 ) {
        x = x - 1;
    }
    print(x);
    return x;
}
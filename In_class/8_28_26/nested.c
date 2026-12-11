{
    const int N = 5;
    int a[N][N];
    for (int j = 0; j < N; j++)
    {
        for (int i = 0; i < N; i++)
        {
            a[i][j] = i + N * j;
            cout << a[i][j] << " ";
        }
        cout << endl;
    }
}

// code works
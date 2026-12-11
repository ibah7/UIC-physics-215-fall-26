{
    // N x N 2D array the holds value 1-25
    // store values in the array and print them to the console

    int array[5][5];
    
    const int N = 5;

    for (int j = 0; j < N; j++)
    {
      for (int i = 0; i < N; i++)
      {
        array[j][i] = i + N*j + 1;
        cout << array[j][i] << " ";
        
      }
      cout << endl;
    }
}
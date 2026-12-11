/*
// problem 2: use nested loops and visualization tools to reproduce the plot ( starting from (1,1) add 
// to x in steps of one 4 times then increase y by one, repeat 4 times)
*/

/*
old code from  class:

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
*/

{
    // get size >> N x N
    const int N = 5;

    // get gap >> delta 
    int delta;
    cout << "how far apart?" << endl;
    cin >> delta;
    /*
    //get points

    // idea: use function get points for one row dump those values in an array, use loop to repeat N times
    // question: can I store in a x matrix and y matrix instead, or x array and y area then print y [1] and x [N] 
    then y[2]  x[N] so on so fourth until y[N] x[N]
    */

    
    // get [N][N] x and y matrix
    int x[N*N]; 
    int y[N*N];
    for (int j = 0; j < N; j++) // N amount of rows
    {
        for (int i = 0; i < N; i++) // N amount of columbs
        {
            x[i + j * N] = 1 + i * delta; // starting from one increase x by delta N amount of times
            y[i + j * N ] = 1 + j * delta; // starting from one increase y by delta N amount of times

            cout <<"(" <<x[i + j * N] << " ,"<< y[i + j * N]<< ") ";
        }
        cout << endl;
    }
    
       


    // make graph starting at (1,1) size of graph (x[N] + 1, y[N] + 1)

    TGraph* gr = new TGraph (N*N,x,y);
    gr->SetTitle("Plot of x vs y");
    gr->SetMarkerStyle(29);
    gr->SetMarkerColor(kRed);
    gr->SetMarkerSize(2);
    gr->Draw("AP");



}

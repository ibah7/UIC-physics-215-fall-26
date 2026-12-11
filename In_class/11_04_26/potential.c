// potential feild

void potential()
{
    // create V[N,N] array for potential field
    const int N = 5; // define the size of the potential field array
    double V_o[N][N];


    //i rows and j columns
    // initialize V to zero fills rows then switches column
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            V_o[i][j] = 0.0;
        }
    }

    //set i=0 to V[0][j] = -1.0 for all j
    for (int j = 0; j < N; j++)
    {
        V_o[0][j] = -1.0;
    }

    //set i=N to V[N][j] = 1.0 for all j
    for (int j = 0; j < N; j++)
    {
        V_o[N-1][j] = 1.0;
    }

    // cout the initial potential field to terminal
    for (int j = 0; j < N; j++)
    {
        for (int i = 0; i < N; i++)
        {
            printf("%f ", V_o[i][j]);
        }
        printf("\n");
    }

    // plot points on TH2D based on the j and i locations and graph the 0 columb and the N-1 columb as red'
    TCanvas *c1 = new TCanvas("c1", "Potential Field", 1600, 600);
    c1->Divide(2, 1);
    TH2D *h1 = new TH2D("h", "Potential Field initial", N, 0, N, N, 0, N);
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            h1->Fill(i, j, V_o[i][j]);
        }
    }
    // set the color of the 0 column to red and the N-1 column to blue,  else white
   
    c1->cd(1);
    h1->Draw("colz");

    double V[N][N];
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            V[i][j] = V_o[i][j];
        }
    }
    //V[2][2] = -1.0;


    for (int k = 0; k < 5; k++)
    {
    // use averages to update the potential field
    // check if that is correct
    for (int i = 1; i < N-1; i++)
    {

        for (int j = 0; j < N; j++)
        {
            if (j == 0)
            {
                V[i][j] = 0.333 * (V[i-1][j] + V[i+1][j] + V[i][j+1]);
            }
            else if (j == N-1)
            {
                V[i][j] = 0.333 * (V[i-1][j] + V[i+1][j] + V[i][j-1]);
            }
            else
            {
                V[i][j] = 0.25 * (V[i-1][j] + V[i+1][j] + V[i][j-1] + V[i][j+1]);
            }
        }
    }

        cout << endl << endl;
        // cout the updated potential field to terminal
        for (int j = 0; j < N; j++)
        {
            for (int i = 0; i < N; i++)
            {
                printf("%f ", V[i][j]);
            }
            printf("\n");
        }
    }


     TH2D *h2 = new TH2D("h2", "Potential Field post charge", N, 0, N, N, 0, N);
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            h2->Fill(i, j, V[i][j]);
        }
    }
    c1->cd(2);
    h2->SetMinimum(-1.001);
    h2->SetMaximum(1.0001);
    h2->Draw("colz");
}
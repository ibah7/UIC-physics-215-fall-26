double f(int x)
{
    double a = gRandom->Uniform();
    double b = gRandom->Uniform();
    double c = gRandom->Uniform();

    return a * exp(-1*(x-b)*(x-b)/(2*c*c));

    
}

void monte_carlo_2()
{
    const int n = 1000; // number of samples
    double x[n]; // array to store the samples
    double y[n]; // array to store the transformed samples
    int A = 0; // min value for random numbers
    int B = 1; // max value for random numbers
    double f[i];

    for (int i = 0; i < n; i++)
    {
        x[i] = gRandom->Uniform();
        y[i]= A + (B - A) * x[i]; // scaled for distribution A to B
        cout << "x[" << i << "] = " << x[i] << ", y[" << i << "] = " << y[i] << endl;
        f[i] = f(y[i]);
    }
    TCanvas *gaussian = new TCanvas("gaussian", "Gaussian Distribution", 800, 600);
    TH1D *histogram = new TH1D("histogram", "Gaussian Distribution", 100, A, B);
    for (int i = 0; i < n; i++)
    {
        histogram->Fill(y[i], f[i]);
    }
    histogram->Draw();
    gaussian->Update();
}
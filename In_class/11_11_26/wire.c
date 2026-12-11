// current carrying wire

double integrate (double F[], const int N, double L, double dx) 
{
    double trap[N+1]; // height of trapezoid aproximation (N+1 points used to make N trapezoids)
    double A_t[N]; // area of each trapezoid step

    // calculate the heights of the trapezoids and areas of each trapezoid
  
    for (int i=0; i < N; i++)
    {
        trap[i] = F[i]; // height of trapezoid is f(x)
    }
    // calculate the areas of N-1 trapezoids and add to total area
    double trap_area = 0;
    A_t[0] = trap[0]*(0.5*dx) + 0.5*(trap[1]-trap[0])*(0.5*dx);
    trap_area += A_t[0];
    for (int i=1; i < N-1; i++)
    {
        A_t[i] = trap[i]*dx + 0.5*(trap[i+1]-trap[i])*dx; // area of rectangle + area of triangle;
        trap_area += A_t[i]; // add each area to total area
    }
    A_t[N-1] = trap[N-1]*(0.5*dx) + 0.5*(trap[N]-trap[N-1])*(0.5*dx);
    trap_area += A_t[N-1];
    return trap_area;
}


// I have a current carring wire and testing points of different Z distances above the wire
// we want to measure the magnetic field strength at each point then after that
// we then add in different x componets to get a Z vs x chart on different magnetic field strengths

void wire()
{
    const int N = 1000; // number of dx
    const int n = 10; // number of z positions
    double L = 2.0; //lenght from center to end
    double dx = 2*L/(N-1); // step size in x direction
    double pi = TMath::Pi();
    double mu_o = 4*pi*1e-7;
    double I = 1.0; // current in the wire
    double x_wire[N]; // array to store x positions
    for (int i=0; i < N; i++)
    {
        x_wire[i] = -L + i*dx;
    }
    double z_wire[n]; // array to store z positions
    for (int i=0; i < n; i++)
    {
        z_wire[i] = i + 1.0; // (1-10)
    }
     double x_z_wire[n+1]; // array to store x positions
        for (int i=0; i < n+1; i++)
        {
            x_z_wire[i] = i-(n/2); // (0-10)
        }
    double B_y_wire[n][n+1]; //n amount of z values and n+1 amount of x values
    for (int k=0; k < n+1; k++) //repeats for each x_z position
    {
        double r_wire[N][n]; // array to store radial distances from the wire at each dx for all z[n]
        for (int i=0; i < N; i++)
        {
            for (int j=0; j < n; j++)
            {
                r_wire[i][j] = sqrt((x_wire[i]+ x_z_wire[k])*(x_wire[i]+ x_z_wire[k]) + z_wire[j]*z_wire[j]); // example radial distance, can be modified as needed
            }
        }
        for (int j=0; j < n; j++)
        {
            double dB_y_wire[N];
            for (int i=0; i < N; i++)
            {
                dB_y_wire[i] = (mu_o*I)/(4*pi)*z_wire[j]/(r_wire[i][j]*r_wire[i][j]*r_wire[i][j])*dx;
            }
            B_y_wire[j][k] = integrate(dB_y_wire, N, L, dx);
            cout << "B[" << j << "]: " << B_y_wire[j][k] << endl;
        }
        // change r values
    }
    TCanvas *c_z = new TCanvas("c_z", "Magnetic Field vs Z", 800, 600);
    TH2D *h_z = new TH2D("h_z", "Magnetic Field vs Z;X (m);Z (m);B (T)", n+1, -n/2, n/2, n, 1.0, n);
    for (int j=0; j < n; j++)
    {
        for (int k=0; k < n+1; k++)
        {
            h_z->SetBinContent(k+1, j+1, B_y_wire[j][k]);
        }
    }
    h_z->Draw("surf1z");
    c_z->Update();
}
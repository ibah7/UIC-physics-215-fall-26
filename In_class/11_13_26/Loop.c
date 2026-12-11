// current carrying loop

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

void Loop()
{
    const int N = 1000; // number of dx
    const int n = 10; // number of z positions
    double R = 0.5; //lenght from center of circle
    double r[N]; //distance from point
    double pi = TMath::Pi();
    double dtheta = 2*pi/N; // step size in theta direction
    double mu_o = 4*pi*1e-7;
    double I = 1.0; // current in the wire

    double theta[N]; // array to store x positions
    double x[N]; // array to store x positions
    double y[N]; // array to store y positions
    for (int i=0; i < N; i++)
    {
        theta[i] = i*dtheta; // start on x interspect counter clockwise
        x[i] = R*cos(theta[i]);
        y[i] = R*sin(theta[i]);
    }
    double z[n]; // array to store z positions
    for (int i=0; i < n; i++)
    {
        z[i] = i + 1.0; // (1-10)
    }
    double x_point[n];
    for (int i=0; i < n; i++)
    {
        x_point[i] = i * 2*R/n; // set x position of the point to 0 (on the z-axis)
    }

    
    double dl = R*dtheta; // differential length element along the loop
    double dl_x;
    double dl_y;
    double B_z[n]; // magnetic field along the z-axis
    double L_x_r_z;

    for (int k=0; k < n; k++)
    {
        for (int i=0; i < N; i++)
        {
            r[i] = TMath::Sqrt((x[i]-x_point[k])*(x[i]-x_point[k]) + y[i]*y[i] + z[k]*z[k]);
        }
    
        for (int i=0; i < n; i++)
        {
            double dB_z[N];
            for (int j=0; j < N-1; j++)
            {
                dl_x = x[j+1]-x[j];
                dl_y = y[j+1]-y[j];  // theta of the circle from the x-axis on xy plane
                L_x_r_z = z[i]*dl_x-dl_y*R; // r_y = z[i] r_x = R
                dB_z[j] = (mu_o*I*(L_x_r_z))/(4*pi*r[j]*r[j]*r[j])*z[i];
            }
            B_z[i] = integrate(dB_z, N, 2*pi, dtheta);
            cout << "B[" << i << "]: " << B_z[i] << endl;
        }
    }
       
    
    TCanvas *c_z = new TCanvas("c_z", "Magnetic Field vs Z", 800, 600);
    TGraph *g_z = new TGraph(n, z, B_z);
    g_z->SetTitle("Magnetic Field vs Z;Z (m);B (T)");
    g_z->Draw();
    c_z->Update();
}
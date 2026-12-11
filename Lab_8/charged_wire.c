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

double sumation (double F[], const int N, double L, double dx) 
{
    double total = 0;
    for (int i = 0; i < N; i++)
    {
        total += F[i];
    }
    return total;
}

// I have a current carring wire and testing points of different Z distances above the wire
// we want to measure the magnetic field strength at each point then after that
// we then add in different x componets to get a Z vs x chart on different magnetic field strengths

void charged_wire()
{

    const int N = 1000; // number of dx
    const int n_wire = 10; // number of z positions
    double L = 2.0; //lenght from center to end
    double dx = 2*L/(N-1); // step size in x direction
    double pi = TMath::Pi();
    double mu_o = 4*pi*1e-7;
    double I = 1.0/mu_o; // current in the wire
    double x_wire[N]; // array to store x positions
    for (int i=0; i < N; i++)
    {
        x_wire[i] = -L + i*dx;
    }
    double z_wire[n_wire]; // array to store z positions
    for (int i=0; i < n_wire; i++)
    {
        z_wire[i] = i + 1.0; // (1-10)
    }
     double x_z_wire[n_wire+1]; // array to store x positions
        for (int i=0; i < n_wire+1; i++)
        {
            x_z_wire[i] = i-(n_wire/2); // (0-10)
        }
    double B_y_wire[n_wire][n_wire+1]; //n amount of z values and n+1 amount of x values
    double Bz_center[n_wire]; // magnetic field along the z-axis at the center of the wire
    for (int k=0; k < n_wire+1; k++) //repeats for each x_z position
    {
        double r_wire[N][n_wire]; // array to store radial distances from the wire at each dx for all z[n_wire]
        for (int i=0; i < N; i++)
        {
            for (int j=0; j < n_wire; j++)
            {
                r_wire[i][j] = sqrt((x_wire[i]+ x_z_wire[k])*(x_wire[i]+ x_z_wire[k]) + z_wire[j]*z_wire[j]); // example radial distance, can be modified as needed
            }
        }
        for (int j=0; j < n_wire; j++)
        {
            double dB_y_wire[N];
            for (int i=0; i < N; i++)
            {
                dB_y_wire[i] = (mu_o*I)/(4*pi)*z_wire[j]/(r_wire[i][j]*r_wire[i][j]*r_wire[i][j])*dx;
            }
            B_y_wire[j][k] = integrate(dB_y_wire, N, L, dx);
            cout << "B[" << j << "]: " << B_y_wire[j][k] << endl;
        }
        if (k == n_wire/2)
        {
            for (int j=0; j < n_wire; j++)
            {
                Bz_center[j] = B_y_wire[j][k];
            }
        }
    }
    // graph of Bz vs z along the center axis
    TCanvas *c_Bz_wire = new TCanvas("c_Bz_wire", "Bz vs z", 800, 600);
    TGraph *gr_Bz_wire = new TGraph(n_wire, z_wire, Bz_center);
    gr_Bz_wire->SetTitle("Magnetic Field Along the z-axis;z [m];B_{z} [T]");
    gr_Bz_wire->SetMarkerStyle(20);
    gr_Bz_wire->SetMarkerSize(1);
    gr_Bz_wire->SetLineColor(kOrange+1);
    gr_Bz_wire->Draw("ALP");

    TCanvas *c_z = new TCanvas("c_z", "Magnetic Field vs Z", 800, 600);
    TH2D *h_z = new TH2D("h_z", "Magnetic Field vs Z;X (m);Z (m);B (T)", n_wire+1, -n_wire/2, n_wire/2, n_wire, 1.0, n_wire);
    for (int j=0; j < n_wire; j++)
    {
        for (int k=0; k < n_wire+1; k++)
        {
            h_z->SetBinContent(k+1, j+1, B_y_wire[j][k]);
        }
    }
    h_z->Draw("surf1z");
    c_z->Update();
   
// current carrying loop-----------------------------------------------------------------------------

    const int n = 21; // number of z positions
    double R = 0.5; // meters
    double dtheta = 2*pi/N; // step size in theta direction
     I = -1.0/mu_o; // current in the wire in amperes(A)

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
    double x_point[n];
      for (int i=0; i < n; i++)
    {
        z[i] = -1.0 + i * 2.0/(n-1); // z from -1 m to +1 m
        x_point[i] = -1.5*R + i * 3.0*R/(n-1); // x from -1.5R to +1.5R
    }

    //segments of the wire
    double dl = R*dtheta; // differential length element along the loop
    double dl_x;
    double dl_y;

    // magnetic field components
    double dB_z[N];
    double dB_x[N];
    double dB_y[N];

    // magnetic field 
    double B_z[n][n]; // magnetic field along the z-axis
    double B_x[n][n]; // magnetic field along the x-axis
    double B_y[n][n]; // magnetic field along the y-axis

    // cross product components
    double L_x_r_z;
    double L_x_r_x;
    double L_x_r_y;

    double r[N]; //distance from point
    double r_x[N]; // x component of distance from point
    double r_y[N]; // y component of distance from point
    double r_z[N]; // z component of distance from point
    for (int X=0; X <n; X++) // repeat for each x position
    {
        for (int Z=0; Z < n; Z++) // repeat for each z position
        {
            for (int i=0; i < N; i++) // radius from each segment
            {
                r[i] = TMath::Sqrt((x[i]-x_point[X])*(x[i]-x_point[X]) + y[i]*y[i] + z[Z]*z[Z]); // distance from point to wire
                r_x[i] = x[i]-x_point[X]; // x component of distance from point to wire
                r_y[i] = y[i]; // y component of distance from point to wire
                r_z[i] = z[Z]; // z component of distance from point to wire
            }
        
            for (int i=0; i < N; i++) // calculate the differential magnetic field at each segment
            {
                dl_x = -R*sin(theta[i])*dtheta; // differential length element in x direction
                dl_y = R*cos(theta[i])*dtheta; // differential length element in y direction

                L_x_r_z = (dl_x*r_y[i]-dl_y*r_x[i]); // cross product of dl and r divided by r^3
                L_x_r_x = (dl_y*r_z[i] - 0*r_y[i]); // cross product of dl and r divided by r^3
                L_x_r_y = (0*r_x[i] - dl_x*r_z[i]); // cross product of dl and r divided by r^3

                dB_z[i] = (mu_o*I/(4*pi))*(L_x_r_z/(r[i]*r[i]*r[i])); // differential magnetic field in z direction
                dB_x[i] = (mu_o*I/(4*pi))*(L_x_r_x/(r[i]*r[i]*r[i])); // differential magnetic field in x direction
                dB_y[i] = (mu_o*I/(4*pi))*(L_x_r_y/(r[i]*r[i]*r[i])); // differential magnetic field in y direction
            }

            B_z[X][Z] = sumation(dB_z, N, 2*pi, dtheta); // integrate to get total magnetic field in z direction
            B_x[X][Z] = sumation(dB_x, N, 2*pi, dtheta); // integrate to get total magnetic field in x direction
            B_y[X][Z] = sumation(dB_y, N, 2*pi, dtheta); // integrate to get total magnetic field in y direction
        }
    }

  
     for (int Z=0; Z < n; Z++)
        {
            cout << "B_z[" << Z << "]: " << B_z[(n-1)/2][Z] << endl;
        }
    
        // Bz vs z along the center axis
    double B_exact[n];

    for (int i=0; i<n; i++)
    {
        B_exact[i] = -(mu_o*I*R*R)/(2*TMath::Power(R*R + z[i]*z[i], 1.5));
    }

    TCanvas *c_Bz = new TCanvas("c_Bz", "Bz vs z", 800, 600);
    TGraph *gr_exact = new TGraph(n, z, B_exact);
    gr_exact->SetTitle("Magnetic Field Along the z-axis;z [m];B_{z} [T]");
    gr_exact->GetXaxis()->SetLimits(0, 1.5);
    gr_exact->SetLineColor(kRed);
    gr_exact->SetLineWidth(2);
    gr_exact->Draw("AL");


    TGraph *gr_Bz = new TGraph(n, z, B_z[(n-1)/2]);
    gr_Bz->SetTitle("Magnetic Field Along the z-axis;z [m];B_{z} [T]");
    gr_Bz->SetMarkerStyle(20);
    gr_Bz->SetMarkerSize(1);
    gr_Bz->SetLineColor(kBlack);
    gr_Bz->Draw("P same ");
    c_Bz->Modified();
    c_Bz->Update();
    
     // Vector field in the x-z plane
    TCanvas *c_vector = new TCanvas("c_vector", "Magnetic Field Vector Field", 800, 600);

    // Create axes for the x-z plane
    TH2F *frame = new TH2F("frame", "Magnetic Field Vector Field;x [m];z [m]",100, -1.5*R, 1.5*R, 100, -1.1, 1.1);
    frame->SetStats(0);
    frame->Draw("AXIS");

    double scale = 0.06; // scales the arrow lengths for visibility

    // Draw an arrow at every grid point
    for (int X = 0; X < n; X++)
    {
        for (int Z = 0; Z < n; Z++)
        {
            TArrow *arrow = new TArrow( x_point[X],z[Z], x_point[X] - scale*B_x[X][Z],z[Z] + scale*B_z[X][Z],0.02, ">");
            arrow->SetLineColor(kBlue);
            arrow->SetLineWidth(1);
            arrow->SetFillColor(kBlue);
            arrow->Draw();
        }
    }

    c_vector->Modified();
    c_vector->Update();

    

    
}
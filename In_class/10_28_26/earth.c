/* goal: make a simulation using euler chromer
of earth orbiting the sun using 1 AU = 1.496e11 m, 1 year = 3.154e7 s, and G = 6.674e-11 m^3/kg/s^2


*/

void earth()
{
    //double G = 6.674e-11; // gravitational constant in m^3/kg/s^2
    //double M_sun = 1.989e30; // mass of the sun in kg
    //double AU = 1.496e11; // astronomical unit in m, just in case
    //double year = 3.154e7; // one year in seconds, prob don't need it
    double t_o = 0; // initial time
    double pi = TMath::Pi(); // pi constant
    double G_M_sun = 4 * pi * pi; // GM in AU^3/year^2, using Kepler's third law
    double a = 0.39; // semi-major axis of orbit in AU
    double e = 0.206; // eccentricity of orbit, 0 for circular orbit
    double b = a * sqrt(1 - e * e); // semi-minor axis of orbit in AU

    // r min = a r max = b

    double v_o = sqrt(G_M_sun * (1 - e) / (a * (1 + e))); // initial velocity for circular orbit in AU/year
    cout << "Initial velocity: " << v_o << " AU/year" << endl;

    double dt = 0.001; // time step for simulation
    int n_steps = 1000; // number of steps to simulate

    double x[n_steps]; // x position of earth
    double y[n_steps]; // y position of earth
    double vx[n_steps]; // x velocity of earth
    double vy[n_steps]; // y velocity of earth

    // initial conditions: earth at (1 AU, 0) with velocity (0, v)
    x[0] = a * (1 + e); // 1 AU
    y[0] = 0;
    vx[0] = 0;
    vy[0] = v_o; // circular orbit velocity AU/year

    double Fg_x= -G_M_sun * x[0] / (x[0]*x[0]*x[0]); // gravitational force x component
    double Fg_y= -G_M_sun * y[0] / (x[0]*x[0]*x[0]); // gravitational force y component

    // the acceleration in the x is 4pi^2 * x / T^2, where T is the period of the orbit, which is 1 year.
    // The acceleration in the y is 4pi^2 * y / T^2. The velocity in the x is vx = dx/dt, and the velocity
    // in the y is vy = dy/dt. The position in the x is x = x + vx * dt, and the position in the y is y = y + vy * dt.

    for (int i = 0; i < n_steps - 1; i++)
    {
        
         double r = sqrt(x[i ] * x[i ] + y[i ] * y[i ]);
        Fg_x = -G_M_sun * x[i ] / (r * r);
        Fg_y = -G_M_sun * y[i ] / (r * r);

         // update velocity using gravitational force
        vx[i + 1] = vx[i] - (G_M_sun* x[i] / pow(r,3)) * dt;
        vy[i + 1] = vy[i] -  (G_M_sun * y[i] / pow(r,3)) * dt;
        // update position using current velocity
        x[i + 1] = x[i] + vx[i+1] * dt;
        y[i + 1] = y[i] + vy[i+1] * dt;

// cout << "Step " << i << ": x = " << x[i] << ", y = " << y[i] << ", vx = " << vx[i] << ", vy = " << vy[i] << endl;

        // update gravitational force based on new position
       

       
    }

    // graph y xs x position of earth
    TCanvas *c_orbit = new TCanvas("c_orbit", "mercury Orbit", 800, 800);
    TGraph *gr_orbit = new TGraph(n_steps);
    for (int i = 0; i < n_steps; i++)
    {
        gr_orbit->SetPoint(i, x[i], y[i]);
    }
    
    // label axes
    gr_orbit->SetTitle("Earth Orbit;X Position (AU);Y Position (AU)");
    // change axis range 
    gr_orbit->GetXaxis()->SetLimits(-0.75, 0.75);
    gr_orbit->SetMinimum(-0.75);
    gr_orbit->SetMaximum(0.75);
    //change axis to be origin centered
    gr_orbit->GetXaxis()->SetTitleOffset(1.5);
    gr_orbit->Draw("AL");

// energy calculatiions------------------------------------------------------

// kenetic energy = 1/2 m v^2, potential energy = -G M m / r, total energy = KE + PE
    
    double KE[n_steps];
    double PE[n_steps];
    double TE[n_steps];

    // M is 1 earth mass unit, so we can ignore it in the calculations. The units of energy will be in AU^2/year^2.
    // so we can easily adjust the code ill implement a ratio of m/M

    double mass_earth = 6.6*pow(10, 24); // mass of earth in earth mass units
    double mass_planet = 2.4*pow(10, 23); // mass of planet in earth mass units ex: mercury
    double mass_ratio = mass_planet / mass_earth; // ratio of planet mass to earth mass

    // revisit these equations, they're producing weird results.
    for (int i = 0; i < n_steps; i++)
    {
        double r = sqrt(x[i] * x[i] + y[i] * y[i]);
        KE[i] = 0.5 * mass_ratio * (vx[i] * vx[i] + vy[i] * vy[i]);
        PE[i] = -G_M_sun * mass_ratio / r ; // is that right? I think it should be -G M m / r, but we are ignoring m, so it should be -G M / r, which is what I have here.
        TE[i] = KE[i] + PE[i];
    }

    // graph total energy vs time
    TCanvas *c_energy = new TCanvas("c_energy", "Total Energy", 1500, 600);
    c_energy->Divide(3, 1);
    TGraph *gr_energy = new TGraph(n_steps);
    TGraph *gr_KE = new TGraph(n_steps);
    TGraph *gr_PE = new TGraph(n_steps);

    for (int i = 0; i < n_steps; i++)
    {
        c_energy->cd(1);
        gr_energy->SetPoint(i, i * dt, TE[i]);
        c_energy->cd(2);
        gr_KE->SetPoint(i, i * dt, KE[i]);
        c_energy->cd(3);
        gr_PE->SetPoint(i, i * dt, PE[i]);

    }
    c_energy->cd(1);
    gr_energy->SetTitle("Total Energy;Time (years);Energy (AU^2/year^2)");
    gr_energy->SetMinimum(-5);
    gr_energy->SetMaximum(5);
    gr_energy->Draw("AL");
    c_energy->cd(2);
    gr_KE->SetTitle("Kinetic Energy;Time (years);Energy (AU^2/year^2)");
    gr_KE->Draw("AL");
    c_energy->cd(3);
    gr_PE->SetTitle("Potential Energy;Time (years);Energy (AU^2/year^2)");
    gr_PE->Draw("AL");


    // find aproximate a,b, and e from the simulation data, using the max and min values of x and y to find a and b, and then using a and b to find e.
    double x_max;
    double x_min;
    double y_max;
    double y_min;

    // find when change goes from from positive to negative and negative to positive,
    //and use those points to find the max and min values of x and y. 
    for (int i = 0; i < n_steps-1; i++)
    {
        if ((x[i+1] - x[i])*(x[i] - x[i-1]) < 0&& x[i] > 0)
        {
            x_max = x[i];
            cout << "x_max: " << x_max << endl;
        }
         if ((x[i+1] - x[i])*(x[i] - x[i-1]) < 0&& x[i] <0)
        {
            x_min = x[i];
           // cout << "x_min: " << x_min << endl;
        }
         if ((y[i+1] - y[i])*(y[i] - y[i-1]) < 0&& y[i] > 0)
        {
            y_max = y[i];
            // cout << "y_max: " << y_max << endl;
        }
         if ((y[i+1] - y[i])*(y[i] - y[i-1]) < 0&& y[i] < 0)
        {
            y_min = y[i];
            // cout << "y_min: " << y_min << endl;
        }
    }

    double a_sim = (x_max - x_min) / 2;
    double b_sim = (y_max - y_min) / 2;
    double e_sim = sqrt(1 - (b_sim * b_sim) / (a_sim * a_sim));
    cout << "Simulated semi-major axis: " << a_sim << " AU" << "actual: " << a << endl;
    cout << "Simulated semi-minor axis: " << b_sim << " AU" << "actual: " << b << endl;
    cout << "Simulated eccentricity: " << e_sim << " actual: " << e << endl;

    // draw the outputs of a, b, and e on the graph of the orbit, using TText to label them
    TText *text_a = new TText(-0.5, 0.5, Form("a = %.3f AU", a_sim));
    text_a->SetTextSize(0.03);
    text_a->Draw();
    TText *text_b = new TText(-0.5, 0.45, Form("b = %.3f AU", b_sim));
    text_b->SetTextSize(0.03);
    text_b->Draw();
    TText *text_e = new TText(-0.5, 0.4, Form("e = %.3f", e_sim));
    text_e->SetTextSize(0.03);
    text_e->Draw();

    // show constant dA/dt, which is the area swept out by the radius vector per unit time, which should be constant for an elliptical orbit.
    double dA_dt[n_steps];
    for (int i = 0; i < n_steps-1; i++)
    {
        double r1 = sqrt(x[i] * x[i] + y[i] * y[i]);
        double r2 = sqrt(x[i+1] * x[i+1] + y[i+1] * y[i+1]);
        double theta = atan2(y[i+1], x[i+1]) - atan2(y[i], x[i]);
        dA_dt[i] = 0.5 * r1 * r2 * sin(theta) / dt;
    }
   TCanvas *c_dA_dt = new TCanvas("c_dA_dt", "dA/dt", 800, 600);
    TGraph *gr_dA_dt = new TGraph(n_steps-1);
    for (int i = 0; i < n_steps-1; i++)
    {
        gr_dA_dt->SetPoint(i, i * dt, dA_dt[i]);
    }
    gr_dA_dt->SetTitle("dA/dt;Time (years);dA/dt (AU^2/year)");
    gr_dA_dt->SetMinimum(-5);
    gr_dA_dt->SetMaximum(5);
    gr_dA_dt->Draw("AL");

    // angular momentum conservation
    double L[n_steps];
    for (int i = 0; i < n_steps-1; i++)
    {
        double r1 = sqrt(x[i] * x[i] + y[i] * y[i]);
        double r2 = sqrt(x[i+1] * x[i+1] + y[i+1] * y[i+1]);
        double theta = atan2(y[i+1], x[i+1]) - atan2(y[i], x[i]);
        L[i] = r1 * r2 * sin(theta) / dt;
    }
    TCanvas *c_L = new TCanvas("c_L", "Angular Momentum", 800, 600);
    TGraph *gr_L = new TGraph(n_steps-1);
    for (int i = 0; i < n_steps-1; i++)
    {
        gr_L->SetPoint(i, i * dt, L[i]);
    }
    gr_L->SetTitle("Angular Momentum;Time (years);L (AU^2/year)");
    gr_L->SetMinimum(-5);
    gr_L->SetMaximum(5);
    gr_L->Draw("AL");
}
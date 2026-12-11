
/*
description/notes:
I will have some simple harmonic oscillatior (SHO) that
ocillates with some frequency f. Over time it will lose 
amplitude due to damping. By changing the coefficient of
damping q I can get critical, underdamped, and overdamped graphs.
I then need to add a driving force (exact solution slide 8/18).
(don't uses exact solution for part 2&3)

one thing to remember is page 12 the acelerations is dependent
on the force of the spring/gravity, force of damping, and any 
driving force applied. When the frequenct omega of the spring/pendulum 
match the frequency of the driving force, resonance occurs.

to do: 
1) Euler, Euler-Cromer, Kutta aproximation energy vs time
2) w/ Euler-ch
3)



4) 
*/


void SHO_lab()
{
    //initial values
    const int N = 2000;
    double t_max= 100;
    double dt= t_max / N;
    double m=1;
    double l= 9.8;
    double g= 9.8;
    double a = 0.1; // damping coefficient
    double theta_o_degrees= 90;
    double theta_o= theta_o_degrees *(2*TMath::Pi()/360);
    const int graph_num = 6;


      double t[N];
    for (int i = 0; i < N; i++) {
        t[i] = i * dt; // assuming a time step of dt
    }


 // exact solutions--------------------------------------------------
    double w_exact[N];
    double theta_exact[N];
    for (int i = 0; i < N; i++) {
        double t = i * dt; // assuming a time step of dt
        theta_exact[i] = theta_o * cos(sqrt(g / l) * t);
        w_exact[i] = -theta_o * sqrt(g / l) * sin(sqrt(g / l) * t);
    }

    double E_exact[N];
    for (int i = 0; i < N; i++) 
    {
        E_exact[i] = 0.5 * m * l * l * (w_exact[i] * w_exact[i] +  g / l * theta_exact[i] * theta_exact[i]);
    }

// euler method for energy vs time

    double w_euler[N];
    w_euler[0]=0;
    double theta_euler[N];
    theta_euler[0] = theta_o;
    for (int i = 0; i < N-1; i++) 
    {
        w_euler[i+1] = w_euler[i] + (- (g / l) * theta_euler[i]) * dt;
        theta_euler[i+1] = theta_euler[i] + w_euler[i] * dt;
    }

   double E_euler[N];
   E_euler[0] = 0.5 * m * l * l * (w_euler[0] * w_euler[0] +  g / l * theta_euler[0] * theta_euler[0]);
   for (int i = 0; i < N-1; i++) 
   {
       E_euler[i+1] = 0.5 * m * l * l * (w_euler[i+1] * w_euler[i+1] +  g / l * theta_euler[i+1] * theta_euler[i+1]);
   }

// kutta method for energy vs time
   double w_kutta[N];
    w_kutta[0]=0;
    double theta_kutta[N];
    double theta_kutta_prime[N];
    double w_kutta_prime[N];
    theta_kutta[0] = theta_o;
    w_kutta_prime[0] = w_kutta[0]- (g / l) * theta_kutta[0] * 0.5 * dt;
    theta_kutta_prime[0] = theta_kutta[0]+ w_kutta_prime[0]*0.5 * dt;
    for (int i = 0; i < N-1; i++) 
    {
        w_kutta_prime[i] = w_kutta[i]- (g / l) * theta_kutta[i] * 0.5 * dt;
        theta_kutta_prime[i] = theta_kutta[i]+ w_kutta_prime[i]*0.5 * dt;
        w_kutta[i+1] = w_kutta[i] + (- (g / l) * theta_kutta_prime[i]) * dt;
        theta_kutta[i+1] = theta_kutta[i] + w_kutta_prime[i] * dt;
    }

   double E_kutta[N];
   E_kutta[0] = 0.5 * m * l * l * (w_kutta[0] * w_kutta[0] +  g / l * theta_kutta[0] * theta_kutta[0]);
   for (int i = 0; i < N-1; i++) 
   {
       E_kutta[i+1] = 0.5 * m * l * l * (w_kutta[i+1] * w_kutta[i+1] +  g / l * theta_kutta[i+1] * theta_kutta[i+1]);
   }

   double w_cromer[N];
    w_cromer[0]=0;
    double theta_cromer[N];
    theta_cromer[0] = theta_o;
     for (int i = 0; i < N-1; i++) 
        {
            w_cromer[i+1] = w_cromer[i] + (- (g / l) * theta_cromer[i]) * dt;
            theta_cromer[i+1] = theta_cromer[i] + w_cromer[i+1] * dt;
        }

   double E_cromer[N];
    E_cromer[0] = 0.5 * m * l * l * (w_cromer[0] * w_cromer[0] +  g / l * theta_cromer[0] * theta_cromer[0]);
    for (int i = 0; i < N-1; i++) 
    {
        E_cromer[i+1] = 0.5 * m * l * l * (w_cromer[i+1] * w_cromer[i+1] +  g / l * theta_cromer[i+1] * theta_cromer[i+1]);
    }
      
 
    
    // print results

    // energy vs time for all aproximation methods
    TCanvas *c3 = new TCanvas("c3", "Energy vs Time for all aproximation methods", 1800, 400);
    c3->Divide(4, 1);

    c3->cd(1);
    TGraph *E_euler_vs_time = new TGraph(N,t,E_euler);
    E_euler_vs_time->SetTitle("Energy vs Time (Euler);Time;Energy");
    E_euler_vs_time->Draw("AL");

    c3->cd(2);
    TGraph *E_kutta_vs_time = new TGraph(N,t,E_kutta);
    E_kutta_vs_time->SetTitle("Energy vs Time (kutta)");
    E_kutta_vs_time->Draw("AL");

    c3->cd(3);
    TGraph *E_cromer_vs_time = new TGraph(N,t,E_cromer);
    E_cromer_vs_time->SetTitle("Energy vs Time (euler-cromer)");
    E_cromer_vs_time->Draw("AL");

    c3->cd(4);
    TGraph *E_vs_time = new TGraph(N,t,E_exact);
    E_vs_time->GetYaxis()->SetMaxDigits(3);
    c3->SetLeftMargin(0.15); //
    E_vs_time->GetYaxis()->SetLabelSize(0.04);
    E_vs_time->SetTitle("Energy vs Time;Time;Energy");
    E_vs_time->Draw("AL");
    E_vs_time->GetYaxis()->SetRangeUser(118.47, 118.50);



//part 2 

    
    double w_drive[N];
    double theta_drive[N];
    double f = 2.0; // driving force amplitude
    double omega_d = 2.0; // driving force frequency
    double q = 2*(g/l); // damping coefficient for the driven pendulum
    theta_drive[0] = theta_o;
    w_drive[0]=0;

    double E_drive[N];
    E_drive[0] = 0.5 * m * l * l * (w_drive[0] * w_drive[0] +  g / l * theta_drive[0] * theta_drive[0]);

    double w_damp_drive[N];
    w_damp_drive[0]=0;
    double theta_damp_drive[N];
    theta_damp_drive[0] = theta_o;

    double E_damp_drive[N];
    E_damp_drive[0] = 0.5 * m * l * l * (w_damp_drive[0] * w_damp_drive[0] +  g / l * theta_damp_drive[0] * theta_damp_drive[0]);

   TCanvas *c4 = new TCanvas("c4", "Trajectory of ideal, drive, and damped driven pendulum", 1800, 400);
    c4->Divide(1, 3);

    int colors[] = {kRed, kBlue, kGreen};
   for (int i = 0; i < 3; i++) 
   {

        q = 2*(g/l) - g/l + i * g/l; //(under, crit, over)

    // ideal Aproximated solutions (Euler cromer)-----------------------------
      
        for (int i = 0; i < N-1; i++) 
        {
            w_cromer[i+1] = w_cromer[i] + (- (g / l) * theta_cromer[i]) * dt;
            theta_cromer[i+1] = theta_cromer[i] + w_cromer[i+1] * dt;
        }

   
    for (int i = 0; i < N-1; i++) 
    {
        E_cromer[i+1] = 0.5 * m * l * l * (w_cromer[i+1] * w_cromer[i+1] +  g / l * theta_cromer[i+1] * theta_cromer[i+1]);
    }
    

    // driving force {check this} --------------------------------------------------------
        
        for (int i = 0; i < N-1; i++) // remove damp and add drive
        {
            w_drive[i+1] = w_drive[i] + (- (g / l) * theta_drive[i] -q* w_drive[i] + f * sin(omega_d * t[i])) * dt;
            theta_drive[i+1] = theta_drive[i] + w_drive[i+1] * dt;
        }

  
    for (int i = 0; i < N-1; i++) 
    {
        E_drive[i+1] = 0.5 * m * l * l * (w_drive[i+1] * w_drive[i+1] +  g / l * theta_drive[i+1] * theta_drive[i+1]);
    }

    // damp and drive 
    
    for (int i = 0; i < N-1; i++) // remove damp and add drive
    {
        w_damp_drive[i+1] = w_damp_drive[i] + (- (g / l) * theta_damp_drive[i] -q* w_damp_drive[i] + f * sin(omega_d * t[i]) + (- a * w_damp_drive[i])) * dt;
        theta_damp_drive[i+1] = theta_damp_drive[i] + w_damp_drive[i+1] * dt;
    }

    
    for (int i = 0; i < N-1; i++) 
    {
        E_damp_drive[i+1] = 0.5 * m * l * l * (w_damp_drive[i+1] * w_damp_drive[i+1] +  g / l * theta_damp_drive[i+1] * theta_damp_drive[i+1]);
    }


        // grpah trajectory of ideal, drive, and damped driven pendulum on same canvas
         int color = colors[i];

        // graphs under, critical, and over damping
        if (i == 0)
        {
            c4->cd(1);
            TGraph *theta_ideal_vs_time = new TGraph(N,t,theta_exact);
            theta_ideal_vs_time->SetTitle("Theta ideal vs Time ");
            theta_ideal_vs_time->SetLineColor(color);
            theta_ideal_vs_time->SetLineWidth(2);
            theta_ideal_vs_time->Draw("AL");
            theta_ideal_vs_time->GetXaxis()->SetTitle("Time");
            theta_ideal_vs_time->GetYaxis()->SetTitle("Theta");

            c4->cd(2);
            TGraph *theta_drive_vs_time = new TGraph(N,t,theta_drive);
            theta_drive_vs_time->SetTitle("Theta drive vs Time ");
            theta_drive_vs_time->SetLineColor(color);
            theta_drive_vs_time->SetLineWidth(2);
            theta_drive_vs_time->Draw("AL");
            theta_drive_vs_time->GetXaxis()->SetTitle("Time");
            theta_drive_vs_time->GetYaxis()->SetTitle("Theta");


            c4->cd(3);
            TGraph *theta_damp_drive_vs_time = new TGraph(N,t,theta_damp_drive);
            theta_damp_drive_vs_time->SetTitle("Theta damped driven vs Time ");
            theta_damp_drive_vs_time->SetLineColor(color);
            theta_damp_drive_vs_time->SetLineWidth(2);
            theta_damp_drive_vs_time->Draw("AL");
            theta_damp_drive_vs_time->GetXaxis()->SetTitle("Time");
            theta_damp_drive_vs_time->GetYaxis()->SetTitle("Theta");
        }

        else
        {
               c4->cd(1);
        TGraph *theta_ideal_vs_time = new TGraph(N,t,theta_exact);
        theta_ideal_vs_time->SetTitle("Theta vs Time (Ideal);Time;Theta");
        theta_ideal_vs_time->SetLineColor(color);
        theta_ideal_vs_time->SetLineWidth(2);
        theta_ideal_vs_time->Draw("L same");

         c4->cd(2);
        TGraph *theta_drive_vs_time = new TGraph(N,t,theta_drive);
        theta_drive_vs_time->SetTitle("Theta vs Time (Drive);Time;Theta");
        theta_drive_vs_time->SetLineColor(color);
        theta_drive_vs_time->SetLineWidth(2);
        theta_drive_vs_time->Draw("L same");


        c4->cd(3);
        TGraph *theta_damp_drive_vs_time = new TGraph(N,t,theta_damp_drive);
        theta_damp_drive_vs_time->SetTitle("Theta vs Time (Damped Driven);Time;Theta");
        theta_damp_drive_vs_time->SetLineColor(color);
        theta_damp_drive_vs_time->SetLineWidth(2);
        theta_damp_drive_vs_time->Draw("L same");
        }
    }

    // Part 3: Driven pendulum with multiple driving frequencies

    TCanvas *c5 = new TCanvas("c5", "Driven Pendulum: Different Driving Frequencies", 1000, 600);

    double omega_min = 0.2;
    double omega_max = 3.0;
    const int omega_points = 6;

    int omega_colors[] = { kRed, kBlue, kGreen+2, kMagenta, kOrange+7, kCyan+2};

    // Create one legend for all frequency curves
    TLegend *legend = new TLegend(0.72, 0.65, 0.89, 0.89);

    // Track the largest amplitude across all simulations
    double max_abs_theta = TMath::Abs(theta_o);

    // Keep a pointer to the first graph so we can adjust its axis
    TGraph *first_graph = nullptr;

    for (int j = 0; j < omega_points; j++)
    {
        double omega_d_scan = omega_min + j * (omega_max - omega_min) / (omega_points - 1);

        double theta_scan[N];
        double w_scan[N];

        // Same initial conditions for every frequency
        theta_scan[0] = theta_o;
        w_scan[0] = 0.0;

        // Euler-Cromer simulation
        for (int i = 0; i < N - 1; i++)
        {
            w_scan[i+1] = w_scan[i] + (-(g/l) * theta_scan[i] - a * w_scan[i] + f * sin(omega_d_scan * t[i])) * dt;

            theta_scan[i+1] = theta_scan[i] + w_scan[i+1] * dt;

            // Update the largest absolute amplitude
            if (TMath::Abs(theta_scan[i+1]) > max_abs_theta)
            {
                max_abs_theta = TMath::Abs(theta_scan[i+1]);
            }
        }

        // Create graph for this driving frequency
        TGraph *theta_omega = new TGraph(N, t, theta_scan);

        theta_omega->SetLineColor(omega_colors[j]);
        theta_omega->SetLineWidth(2);

        if (j == 0)
        {
            theta_omega->SetTitle(
                "Driven Pendulum: Different Driving Frequencies;Time;#theta");

            theta_omega->Draw("AL");
            first_graph = theta_omega;
        }
        else
        {
            theta_omega->Draw("L SAME");
        }

        // Add THIS graph and its frequency to the shared legend
        legend->AddEntry(theta_omega, Form("#omega_{D} = %.2f", omega_d_scan),"l");
    }

    // Adjust the y-axis to fit the largest amplitude, with 10% padding
    first_graph->SetMinimum(-1.1 * max_abs_theta);
    first_graph->SetMaximum( 1.1 * max_abs_theta);

    // Draw the completed legend once, after all curves are added
    legend->Draw();

    // Refresh the canvas with the new axis limits
    c5->Modified();
    c5->Update();
}
    
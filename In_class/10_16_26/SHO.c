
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
1) add aproximation  
2) Implement dampening (critical, underdamped, overdamped)

^^ here, check if equations are correct. theta vs time
    is broken right now

3) Add driving force (create beats from slide 10/18)
4) Aff frequency scan for driving force frequencies in amplitude vs omega graphs

*/


void SHO()
{
    //initial values
    const int N = 2000;
    double t_max= 100;
    double dt= t_max / N;
    double m=1;
    double l= 9.8;
    double g= 9.8;
    double a = 0.1; // damping coefficient
    double theta_max_degrees= 90;
    double theta_max= theta_max_degrees *(2*TMath::Pi()/360);
    double theta_o_degrees= 10;
    double theta_o= theta_o_degrees *(2*TMath::Pi()/360);
    const int graph_num = 6;

   
    double theta_graphs[graph_num];
    double theta_graphs_degrees[graph_num];
    for (int i = 0; i < graph_num; i++) {
        double t = i * dt; // assuming a time step of dt
        theta_graphs[i] = theta_o + i* (theta_max - theta_o) / (graph_num - 1);
        theta_graphs_degrees[i] = theta_graphs[i] * 360 / (2 * TMath::Pi());
    }

      double t[N];
    for (int i = 0; i < N; i++) {
        t[i] = i * dt; // assuming a time step of dt
    }


 // exact solutions--------------------------------------------------
    double w_exact[N];
    double theta_exact[N];
    for (int i = 0; i < N; i++) {
        double t = i * dt; // assuming a time step of dt
        theta_exact[i] = theta_max * cos(sqrt(g / l) * t + theta_o);
        w_exact[i] = -theta_max * sqrt(g / l) * sin(sqrt(g / l) * t + theta_o);
    }

    double E_exact[N];
    for (int i = 0; i < N; i++) 
    {
        E_exact[i] = 0.5 * m * l * l * (w_exact[i] * w_exact[i] +  g / l * theta_exact[i] * theta_exact[i]);
    }
      
 // Aproximated solutions (Euler cromer)-----------------------------
    double w_damp[N];
    w_damp[0]=0;
    double theta_damp[N];
    theta_damp[0] = theta_o;
    for (int i = 0; i < N-1; i++) 
    {
        w_damp[i+1] = w_damp[i] + (- (g / l) * theta_damp[i]- a * w_damp[i]) * dt;
        theta_damp[i+1] = theta_damp[i] + w_damp[i+1] * dt;
    }

   double E_damp[N];
   E_damp[0] = 0.5 * m * l * l * (w_damp[0] * w_damp[0] +  g / l * theta_damp[0] * theta_damp[0]);
   for (int i = 0; i < N-1; i++) 
   {
       E_damp[i+1] = 0.5 * m * l * l * (w_damp[i+1] * w_damp[i+1] +  g / l * theta_damp[i+1] * theta_damp[i+1]);
   }
    
    // print results


    //exact solutions:
    TCanvas *c1 = new TCanvas("c1", "Pendulum exact soluations", 1200, 400);
    c1->Divide(3, 1);

    c1->cd(1); // select the first pad for theta vs time
    TGraph *theta_vs_time = new TGraph(N,t,theta_graphs_degrees);
    theta_vs_time->SetTitle("Theta vs Time;Time;Theta");
    theta_vs_time->Draw("AL");
 
    c1->cd(2); // select the third pad for energy vs time
    TGraph *E_vs_time = new TGraph(N,t,E_exact);
    E_vs_time->SetTitle("Energy vs Time;Time;Energy");
    E_vs_time->Draw("AL");

    c1->cd(3); // select the third pad for angular velocity vs theta
    TGraph *w_vs_theta = new TGraph(N,theta_exact,w_exact);
    w_vs_theta->SetTitle("Angular Velocity vs Theta;Theta;Angular Velocity");
    w_vs_theta->Draw("AL");

    //aproximated solutions:
    TCanvas *c2 = new TCanvas("c2", "Pendulum aproximated soluations", 1200, 400);
    c2->Divide(3, 1);

    c2->cd(1); // select the first pad for theta vs time
    TGraph *theta_damp_vs_time = new TGraph(N,t,theta_graphs_degrees);
    theta_damp_vs_time->SetTitle("Theta vs Time;Time;Theta");
    theta_damp_vs_time->Draw("AL");

    c2->cd(2); // select the third pad for energy vs time
    TGraph *E_damp_vs_time = new TGraph(N,t,E_damp);
    E_damp_vs_time->SetTitle("Energy vs Time;Time;Energy");
    E_damp_vs_time->Draw("AL");

    c2->cd(3); // select the third pad for angular velocity vs theta
    TGraph *w_damp_vs_theta = new TGraph(N,theta_exact,w_damp);
    w_damp_vs_theta->SetTitle("Angular Velocity vs Theta;Theta;Angular Velocity");
    w_damp_vs_theta->Draw("AL");
}
    
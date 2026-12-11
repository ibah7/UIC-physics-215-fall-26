
// this is going to model a pendulum (mass ona string) occilating
// graph: theta vs time, energy vs time, angular velocity vs theta

//energy equation for small angels:
//0.5ml^2 (w^2+9g/l)theta^2)

// theta_o= maximum theta
//phi= initial angle

// exect solution
//theta = theta_o sin((sqrt(g/l)-w)*t+phi)

/*
to do: 
1) write euler for y position vs time of ocilating system
2) use eler-cromer method
3) use RK method
4) graph energy vs time


*/
void pendulum()
{
    //initial values
    double N = 20;
    double t_max= 10;
    double dt= t_max/N;
    double m=1;
    double l= 9.8;
    double g= 9.8;
    double theta_max_degrees= 60;
    double theta_max= theta_max_degrees *(2*TMathPI()/360);
    double theta_o_degrees= 60;
    double theta_o= theta_o_degrees *(2*TMathPI()/360);

    // exact solutions
    double theta_exact[N];
    for (int i = 0; i < N; i++) {
        double t = i * dt; // assuming a time step of dt
        theta_exact[i] = theta_max * sin((sqrt(g / l) - theta_o) * t + theta_o);
    }

    double w_exact[N];
    for (int i = 0; i < N; i++) {
        double t = i * dt; // assuming a time step of dt
        w_exact[i] = (sqrt(g / l) - theta_o) * theta_max * cos((sqrt(g / l) - theta_o) * t + theta_o);
    }

    double E_exact[N];
    for (int i = 0; i < N; i++) 
    {
        E_exact[i] = 0.5 * m * l * l * (w_exact[i] * w_exact[i] +  g / l * theta_exact[i] * theta_exact[i]);
    }

    double t[N];
    for (int i = 0; i < N; i++) {
        t[i] = i * dt;
    }
    // print results

    TCanvas *c1 = new TCanvas("c1", "Pendulum exact soluations", 800, 600);
    c1->Divide(3, 1);

    c1->cd(1); // select the first pad for theta vs time
    TGraph *theta_vs_time = new TGraph(N,t,theta_exact);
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
}
    
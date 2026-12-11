/*

using the taylor expansion of sin, when we say
sin(x) ≈ x its linear, but when we use higher order 
terms of the Taylor series, we get a more accurate approximation of sin(x)
that is  not longer linear.

task: compair two nearly identical systems by making a
delta theta vs time graph (approximation vs exact)

*/

void Chaos_SHO()
{
    //initial values
    const int N = 2000;
    double t_max= 100;
    double dt= t_max / N;
    double m=1;
    double l= 9.8;
    double g= 9.8;
    double omega_d = 2.0/3;
    double q = 0.5; // drag coefficient
    double F_d = 0.5; // driving force amplitude

    double theta_o_a= 0.2;
    double theta_o_a_degrees= theta_o_a * (180 / 3.141592653589793);
    double theta_o_b= 0.25;
    double theta_o_b_degrees= theta_o_b * (180 / 3.141592653589793);
    double w_o = 0;


    //euler-cromer method
    double theta_a[N];
    theta_a[0] = theta_o_a;
    double w_a[N];
    w_a[0] = w_o;
    double t[N];
    double theta_b[N];
    theta_b[0] = theta_o_b;
    double w_b[N];
    w_b[0] = w_o;
    t[0] = 0;
    for (int i = 0; i < N-1; i++)
    {
        t[i+1] = t[i] + dt;
    }
  
   
    TCanvas *c1 = new TCanvas("c1", "Energy vs Time for all aproximation methods", 600, 900);
    TCanvas *c2 = new TCanvas("c2", "Omega vs Theta for all aproximation methods", 600, 900);
    c1->Divide(2, 3);
    c2->Divide(2, 3);
    double f_d[3] = {0,0.5,1.2};
    for (int j = 0; j < 3; j++)
    {
        for (int i = 0; i < N-1; i++)
        {
            w_a[i+1] = w_a[i] - (g/l) * sin(theta_a[i]) * dt - q * w_a[i] * dt + f_d[j] * sin(omega_d * t[i]) * dt;
            theta_a[i+1] = theta_a[i] + w_a[i+1] * dt;
            while (theta_a[i+1] > 3.141592653589793 )
            {
                theta_a[i+1] -= 2 * 3.141592653589793;
            }
            while (theta_a[i+1] < -3.141592653589793 )
            {
                theta_a[i+1] += 2 * 3.141592653589793;
            }
        }

       
        c1->cd(2*j+1);
        TGraph *E_euler_vs_time = new TGraph(N,t,theta_a);
        E_euler_vs_time->SetTitle("Theta vs Time (Euler);Time;Theta");
        E_euler_vs_time->Draw("AL");

        c2->cd(2*j+1);
        TGraph *omega_vs_theta = new TGraph(N,theta_a,w_a);
        omega_vs_theta->SetTitle("Omega vs Theta;Theta;Omega");
        omega_vs_theta->Draw("A*");
        


    }

  
    for (int j = 0; j < 3; j++)
    {
        for (int i = 0; i < N-1; i++)
        {
            w_b[i+1] = w_b[i] - (g/l) * sin(theta_b[i]) * dt - q * w_b[i] * dt + f_d[j] * sin(omega_d * t[i]) * dt;
            theta_b[i+1] = theta_b[i] + w_b[i+1] * dt;
            while (theta_b[i+1] > 3.141592653589793 )
            {
                theta_b[i+1] -= 2 * 3.141592653589793;
            }
            while (theta_b[i+1] < -3.141592653589793 )
            {
                theta_b[i+1] += 2 * 3.141592653589793;
            }
        }

       
        c1->cd(2*j+2);
        TGraph *E_euler_vs_time_2 = new TGraph(N,t,theta_b);
        E_euler_vs_time_2->SetTitle("Theta vs Time (Euler);Time;Theta");
        E_euler_vs_time_2->Draw("AL");

        c2->cd(2*j+2);
        TGraph *omega_vs_theta_2 = new TGraph(N,theta_b,w_b);
        omega_vs_theta_2->SetTitle("Omega vs Theta;Theta;Omega");
        omega_vs_theta_2->Draw("A*");
        


    }

    // omega vs theta graph
   
}
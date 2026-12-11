
/*
1) y postion equation
2) x position equation
3) make x vs y graph (x min = 0)
4) add air resistance to the equations
5) add non constant air density
6) visualization for 1 angle
7) loop for different launch angles
8) get y max and x max


note: think back to last lab when you wanted to stop at the ground
find first N where y[N] <= 0 (ground level) then break there
have a count function then plot count number of points

note: find max position find when v_y goes from + to -
to find change, muliply v_y[i] * v_y[i+1] and check for sign change
because it will only be negative when the signs are opposite


graphs: without drag, with drag, with non-constant air density trajectories (3:1) 
y max vs angle (histogram), x max vs angle (histogram) (overlay each of the 3 on 2:1)


note: to graph for each angle, do an if statment for j=0 to
draw initial graph conditions and else draw same to get the
subsequent graphs for different angles
*/

void proj_motion()
{
    // coding constants
    const int N = 30; // number of stepts
    double t_max = 20;  //aproximation not calculation
    double dt = t_max/(N-1); // time step for the differential form
    double b = 0.001; //coefficient
    double m = 50.0; // mass of the object
    double g = -9.8; //meters per second
    double B_2 = 0.5; // drag coefficient for air resistance
   
    // changing variables
    double y_o = 100; // initial position at time t = 0
    double x_o = 0; // initial position at time t = 0
    double speed_Kph = 72; // initial speed in km/h
    double o_max = 90; // maximum launch angle in degrees
    double O_deg = 0; // launch angle in degrees
    const int graph_num = 10; // number of different launch angles to graph

    
    // canvas for plotting
    TCanvas *canvas1 = new TCanvas("canvas1", "trajectory vs Time", 100, 100);
    TCanvas *canvas2 = new TCanvas("canvas2", "trajectory vs Time", 100, 100);
    TCanvas *canvas3 = new TCanvas("canvas3", "trajectory vs Time", 100, 100);
    
    

     TCanvas *canvas4 = new TCanvas("canvas4", "Range vs Time", 100, 100);
     TCanvas *canvas5 = new TCanvas("canvas5", "Range vs Time", 100, 100);
  

     double y_max[graph_num] ;
    double x_max[graph_num]; // maximum x position reached

    double y_max_rho[graph_num] ;  // maximum y position reached with variable air density
    double x_max_rho[graph_num]; // maximum x position reached with variable air density

     double y_max_drag[graph_num]; // maximum y position reached with drag
    double x_max_drag[graph_num]; // maximum x position reached with drag

    double angles[graph_num]; // array to store the launch angles in degrees


     
    for (int j = 0; O_deg < o_max; j++)
    {
        O_deg=  j * (o_max/graph_num);
        angles[j] = O_deg; // store the launch angle in degrees
        int colors[] = {kRed, kBlue, kGreen+2, kMagenta, kCyan+1,
                kOrange+1, kViolet, kTeal+2, kPink+1, kGray+2, kAzure+2};

        int color = colors[j % graph_num + 1]; 
    
        //dependents
        double v_o = speed_Kph / 3.6; // meters per second
        double O_rad = O_deg * TMath::Pi() / 180; // launch angle in radians
        double v_x_o = v_o * cos(O_rad); // initial x velocity
        double v_y_o = v_o * sin(O_rad); // initial y velocity

        // time array
        double t[N]; // array to store the time at each time step
        for (int i = 0; i < N; i++)
        {
            t[i] = i * dt; // initialize the time array
        }

    

        //velocities ----------------------------------------------
    
        // y velocity equation 
        double v_y[N]; // array to store the y velocities at each time step
        double v_x[N]; // array to store the x velocities at each time step
        v_x[0] = v_x_o; // initialize the first x velocity
        v_y[0] = v_y_o; // initialize the first y velocity
        int N_y_max= 0; // index at which the maximum y position is reached
        for (int i = 0; i < N-1; i++)
        {
                v_y[i+1] = v_y[i] + g * dt; // update the y velocity using the differential form
                v_x[i+1] = v_x[i]; // update the x velocity (constant in this case)
                if (v_y[i] * v_y[i+1] < 0)
                {
                    // y max reached
                    N_y_max = i;
                     // maximum y position reached

                }
        }

      
      
    
        // velocity equation (with drag)
        double v_y_drag[N]; // array to store the y velocities at each time step
        double v_x_drag[N]; // array to store the x velocities at each time step
        double v_drag[N]; // array to store the total velocities at each time step
        v_y_drag[0] = v_y_o; // initialize the first y velocity
        v_x_drag[0] = v_x_o; // initialize the first x velocity
        v_drag[0] = v_o; // initialize the first total velocity
        int N_y_drag_max = 0 ; // index at which the maximum y position is reached with drag
        for (int i = 0; i < N-1; i++)
        {
            v_x_drag[i+1] = v_x_drag[i] - (B_2/m)*v_x_drag[i]*v_drag[i] * dt; // update the x velocity using the differential form
            v_y_drag[i+1] = v_y_drag[i] + (g - (B_2/m)*v_y_drag[i]*v_drag[i]) * dt; // update the y velocity using the differential form
            v_drag[i+1] = sqrt(v_x_drag[i+1]*v_x_drag[i+1] + v_y_drag[i+1]*v_y_drag[i+1]); // update the total velocity
            // cout << "v_x_drag[" << i+1 << "] = " << v_x_drag[i+1] << ", v_y_drag[" << i+1 << "] = " << v_y_drag[i+1] << ", v_drag[" << i+1 << "] = " << v_drag[i+1] << endl;
            if (v_y_drag[i] * v_y_drag[i+1] < 0)
                {
                    // y max reached
                    N_y_drag_max = i;
                     // maximum y position reached

                }

        }

    // velocity and position equation (drag & variable air density)

        double v_y_dense[N]; // array to store the y velocities at each time step
        double v_x_dense[N]; // array to store the x velocities at each time step
        double v_dense[N]; // array to store the total velocities at each time step
        v_y_dense[0] = v_y_o; // initialize the first y velocity
        v_x_dense[0] = v_x_o; // initialize the first x velocity
        v_dense[0] = v_o; // initialize the first total velocity
        
        double y_dense[N];
        double x_dense[N];
        int count_3;
        y_dense[0] = y_o; // initialize the first y position with drag
        x_dense[0] = x_o; // initialize the first x position with drag
        int N_y_rho_max; // index at which the maximum y position is reached with variable air density
        for (int i = 0; i < N-1; i++)
        {
            v_x_dense[i+1] = v_x_dense[i] + (-exp(-y_dense[i]/y_o) * B_2 * v_dense[i] * v_x_dense[i])/m * dt; // update the x velocity using the differential form
            v_y_dense[i+1] = v_y_dense[i] + (g + (-exp(-y_dense[i]/y_o) * B_2 * v_dense[i] * v_y_dense[i])/m) * dt; // update the y velocity using the differential form
            v_dense[i+1] = sqrt(v_x_dense[i+1]*v_x_dense[i+1] + v_y_dense[i+1]*v_y_dense[i+1]); // update the total velocity
            // cout << "v_x_dense[" << i+1 << "] = " << v_x_dense[i+1] << ", v_y_dense[" << i+1 << "] = " << v_y_dense[i+1] << ", v_dense[" << i+1 << "] = " << v_dense[i+1] << endl;
            y_dense[i+1] = y_dense[i] + v_y_dense[i] * dt; // update the y position using the differential form
            x_dense[i+1] = x_dense[i] + v_x_dense[i] * dt;
            count_3 = i+1;
            if (y_dense[i+1] < 0) { break; }
            if (v_y_dense[i] * v_y_dense[i+1] < 0)
                {
                    // y max reached
                    N_y_rho_max = i;
                     // maximum y position reached

                }
        }
        double y_max_rho = y_dense[N_y_rho_max]; // maximum y position reached with variable air density
        double x_max_rho = x_dense[count_3]; // maximum x position reached with variable air density

    //positions ----------------------------------------------

    // X&Y position
        double y[N]; // array to store the y positions at each time step
        double x[N];
        int count_1;
        y[0] = y_o; // initialize the first y position
        x[0] = x_o;
        for (int i = 0; i < N-1; i++)
        {
            y[i+1] = y[i] + v_y[i] * dt; // update the y position using the differential form
            x[i+1] = x[i] + v_x[i] * dt;
            count_1 = i+1;
            if (y[i+1] < 0) { break; }
        }
        y_max[j] = y[N_y_max];
        x_max[j] = x[count_1]; // maximum x position reached
    
        // X&Y position (with drag)
        double y_drag[N];
        double x_drag[N];
        int count_2;
        y_drag[0] = y_o; // initialize the first y position with drag
        x_drag[0] = x_o; // initialize the first x position with drag
        for (int i = 0; i < N-1; i++)
        {
            y_drag[i+1] = y_drag[i] + v_y_drag[i] * dt; // update the y position using the differential form
            x_drag[i+1] = x_drag[i] + v_x_drag[i] * dt;
            count_2 = i+1;
            if (y_drag[i+1] < 0) { break; }
        }
        y_max_drag[j] = y_drag[N_y_drag_max]; // maximum y position reached with drag
        x_max_drag[j] = x_drag[count_2]; // maximum x position reached with drag

    

    // graphing the results--------------------------------------------------------------------

        //  Plot x vs y

            canvas1->cd();
            if (j == 0)
            {
                 
                TGraph *graph = new TGraph(count_1, x, y);
                graph->SetLineStyle(20); //look up line styles
                graph->SetLineColor(color);
                graph->SetMarkerSize(1.5);
                graph->GetXaxis()->SetTitle("x (m)");
                graph->GetYaxis()->SetTitle("y (m)");
                graph->SetTitle("Position vs Time");
                graph->Draw("AL");
            }
            else
            {

                TGraph *graph = new TGraph(count_1, x, y);
                graph->SetLineStyle(20); //look up line styles
                graph->SetLineColor(color);
                graph->SetMarkerSize(1.5);
                graph->Draw("L same");
            }

            // plot x vs y with drag
            canvas2->cd();
             if (j == 0)
            {
               
                TGraph *graph_drag = new TGraph(count_2, x_drag, y_drag);
                graph_drag->Draw("AL");
                graph_drag->SetTitle("Position vs Time (with drag)");
                graph_drag->GetXaxis()->SetTitle("x (m)");
                graph_drag->GetYaxis()->SetTitle("y (m)");
                 graph_drag->SetLineStyle(20);
                graph_drag->SetLineColor(color);
                graph_drag->SetMarkerSize(1.5);
            }
            else
            {
                TGraph *graph_drag = new TGraph(count_2, x_drag, y_drag);
                graph_drag->Draw("L same");
                graph_drag->SetLineStyle(20);
                graph_drag->SetLineColor(color);
                graph_drag->SetMarkerSize(1.5);
            }
           

            //plot x vs y with variable air density
            canvas3->cd();
            if (j == 0)
            {
                TGraph *graph_rho = new TGraph(count_3, x_dense, y_dense);
                graph_rho->Draw("AL");
                graph_rho->SetTitle("Position vs Time (with variable air density)");
                graph_rho->GetXaxis()->SetTitle("x (m)");
                graph_rho->GetYaxis()->SetTitle("y (m)");
                graph_rho->SetLineStyle(20);
                graph_rho->SetLineStyle(20);
                graph_rho->SetLineColor(color);
                graph_rho->SetMarkerSize(1.5);
            }
            else
            {
                TGraph *graph_rho = new TGraph(count_3, x_dense, y_dense);
                graph_rho->Draw("L same");
                graph_rho->SetLineStyle(20);
                graph_rho->SetLineColor(color);
                graph_rho->SetMarkerSize(1.5);
            }
    }

    canvas4->cd();
    // histogram for x max, x drag max, and x max rho vs angle

    TH1F *hist_x_max_drag = new TH1F("hist_x_max_drag", "X Max Drag vs Angle", graph_num-1, 0, graph_num-1);
    for (int i = 0; i < graph_num-1; i++) {
        hist_x_max_drag->Fill(angles[i], x_max_drag[i]);
    }
    hist_x_max_drag->Draw();


    TH1F *hist_x_max_rho = new TH1F("hist_x_max_rho", "X Max Rho vs Angle", graph_num-1, 0, graph_num-1);
    for (int i = 0; i < graph_num-1; i++) {
        hist_x_max_rho->Fill(angles[i], x_max_rho[i]);
    }
    hist_x_max_rho->Draw();


    TH1F *hist_x_max = new TH1F("hist_x_max", "X Max vs Angle", graph_num-1, 0, graph_num-1);
    hist_x_max->GetXaxis()->SetTitle("Angle (degrees)");
    for (int i = 0; i < graph_num-1; i++) {
        hist_x_max->Fill(angles[i], x_max[i]);

    }
    hist_x_max->Draw();



    canvas5->cd();

    // histogram for y max drag and y max rho vs angle
    TH1F *hist_y_max_drag = new TH1F("hist_y_max_drag", "Y Max Drag vs Angle", graph_num-1, 0, graph_num-1);
    for (int i = 0; i < graph_num-1; i++) {
        hist_y_max_drag->Fill(angles[i], y_max_drag[i]);
    }
    hist_y_max_drag->Draw();

    TH1F *hist_y_max_rho = new TH1F("hist_y_max_rho", "Y Max Rho vs Angle", graph_num-1, 0, graph_num-1);
    for (int i = 0; i < graph_num-1; i++) {
        hist_y_max_rho->Fill(angles[i], y_max_rho[i]);
    }
    hist_y_max_rho->Draw();
    // histogram for y max vs angle
    
    TH1F *hist_y_max = new TH1F("hist_y_max", "Y Max vs Angle", graph_num-1, 0, graph_num-1);
    for (int i = 0; i < graph_num-1; i++) {
        hist_y_max->Fill(angles[i], y_max[i]);
    }
    hist_y_max->Draw();
}


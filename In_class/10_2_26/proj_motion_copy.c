
/*
1) y postion equation
2) x position equation
3) make x vs y graph (x min = 0)
4) add air resistance to the equations
5) add non constant air density
6) visualization for 1 angle
7) loop for different launch angles


note: think back to last lab when you wanted to stop at the ground
find first N where y[N] <= 0 (ground level) then break there
have a count function then plot count number of points

note: find max position find when v_y goes from + to -
to find change, muliply v_y[i] * v_y[i+1] and check for sign change
because it will only be negative when the signs are opposite


graphs: without drag, with drag, with non-constant air density, 
y max vs angle (histogram), x max vs angle (histogram)


note: to graph for each angle, do an if statment for j=0 to
draw initial graph conditions and else draw same to get the
subsequent graphs for different angles
*/


void proj_motion_restored()
{
    // coding constants
    const int N = 2000; // number of stepts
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
    int graph_num = 10; // number of different launch angles to graph

    TCanvas *canvas = new TCanvas("canvas", "Position vs Time", 800, 600);
    TCanvas *canvas_drag = new TCanvas("canvas_drag", "Position vs Time (with drag)", 800, 600);
    TCanvas *canvas_rho = new TCanvas("canvas_rho", "Position vs Time (with variable air density)", 800, 600);

    int colors[] = {kRed, kBlue, kGreen+2, kMagenta, kCyan+1,
                    kOrange+1, kViolet, kTeal+2, kPink+1, kGray+2, kAzure+2};

    for (int j = 0; j <= graph_num; j++)
    {
        O_deg = j * (o_max/graph_num);
        int color = colors[j % 11];
    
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
        for (int i = 0; i < N-1; i++)
        {
                v_y[i+1] = v_y[i] + g * dt; // update the y velocity using the differential form
                v_x[i+1] = v_x[i]; // update the x velocity (constant in this case)
        }

    //    // y max
    //    int N_y_max;
    //    for (int i = 0; i < N-1; i++)
    //    {

    //        if (v_y[i] * v_y[i+1] < 0)
    //        {
    //            // y max reached
    //            N_y_max = i;
    //            break;
    //        }
    //    }
    //    double y_max = y[N_y_max]; // maximum y position reached
    
        // velocity equation (with drag)
        double v_y_drag[N]; // array to store the y velocities at each time step
        double v_x_drag[N]; // array to store the x velocities at each time step
        double v_drag[N]; // array to store the total velocities at each time step
        v_y_drag[0] = v_y_o; // initialize the first y velocity
        v_x_drag[0] = v_x_o; // initialize the first x velocity
        v_drag[0] = v_o; // initialize the first total velocity
        for (int i = 0; i < N-1; i++)
        {
            v_x_drag[i+1] = v_x_drag[i] - (B_2/m)*v_x_drag[i]*v_drag[i] * dt; // update the x velocity using the differential form
            v_y_drag[i+1] = v_y_drag[i] + (g - (B_2/m)*v_y_drag[i]*v_drag[i]) * dt; // update the y velocity using the differential form
            v_drag[i+1] = sqrt(v_x_drag[i+1]*v_x_drag[i+1] + v_y_drag[i+1]*v_y_drag[i+1]); // update the total velocity
            // cout << "v_x_drag[" << i+1 << "] = " << v_x_drag[i+1] << ", v_y_drag[" << i+1 << "] = " << v_y_drag[i+1] << ", v_drag[" << i+1 << "] = " << v_drag[i+1] << endl;

        }

        // ^^^ this section is not working right now ^^^
        // 1) check the equation

    /*   // y max
    int N_y_drag_max;
    for (int i = 0; i < N-1; i++)
    {

        if (v_y_drag[i] * v_y_drag[i+1] < 0)
        {
            // y max reached
            N_y_drag_max = i;
            break;
        }
    }
    double y_drag_max = y_drag[N_y_drag_max]; // maximum y position reached with drag
    */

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
        }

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

    

    // graphing the results--------------------------------------------------------------------

        //  Plot x vs y
        canvas->cd();

        TGraph *graph = new TGraph(count_1, x, y);
        graph->SetLineStyle(20);
        graph->SetLineColor(color);
        graph->SetMarkerSize(1.5);
        graph->SetTitle("Position vs Time");

        if (j == 0)
        {
            graph->GetXaxis()->SetTitle("x (m)");
            graph->GetYaxis()->SetTitle("y (m)");
            graph->Draw("AL");
        }
        else
        {
            graph->Draw("L same");
        }

        // plot x vs y with drag
        canvas_drag->cd();

        TGraph *graph_drag = new TGraph(count_2, x_drag, y_drag);
        graph_drag->SetLineStyle(20);
        graph_drag->SetLineColor(color);
        graph_drag->SetMarkerSize(1.5);
        graph_drag->SetTitle("Position vs Time (with drag)");

        if (j == 0)
        {
            graph_drag->GetXaxis()->SetTitle("x (m)");
            graph_drag->GetYaxis()->SetTitle("y (m)");
            graph_drag->Draw("AL");
        }
        else
        {
            graph_drag->Draw("L same");
        }

        // plot x vs y with variable air density
        canvas_rho->cd();

        TGraph *graph_rho = new TGraph(count_3, x_dense, y_dense);
        graph_rho->SetLineStyle(20);
        graph_rho->SetLineColor(color);
        graph_rho->SetMarkerSize(1.5);
        graph_rho->SetTitle("Position vs Time (with variable air density)");

        if (j == 0)
        {
            graph_rho->GetXaxis()->SetTitle("x (m)");
            graph_rho->GetYaxis()->SetTitle("y (m)");
            graph_rho->Draw("AL");
        }
        else
        {
            graph_rho->Draw("L same");
        }
    }
}

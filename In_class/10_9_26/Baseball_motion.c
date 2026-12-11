/*
Lab 3: baseball motion

1.) have trajectory of a baseball
2.) add drag force
3.) calculate range (x_max) of ball hit at 110
    mph (49.1744m/s) by using varying degree in 
    1 degree intervals.
4.) determine inital angle for min & max range 
    of ball hit at 110 mph in 25 mph headwind 
    and for tailwind.
5.) Find range for 120 mph & 100 mph, answer what
    is the relation between kenetic energy and
    maximum range

to do:
1.) add head/tail wind in velocity equations
2.) move on to step 4

*/

void baseball_motion()
{
    // coding constants
    const int N = 200; // number of stepts
    double t_max = 20;  //aproximation not calculation
    double dt = t_max/(N-1); // time step for the differential form
    double m = 0.145; // mass of the baseball in kg
    double g = -9.8; //meters per second
    double B_2 = 0.5; // drag coefficient for air resistance
   
    // changing variables
    double y_o = 100; // initial position at time t = 0
    double x_o = 0; // initial position at time t = 0
    double speed_mph = 110; // initial speed in mph
    double wind_speed = 100; // wind speed in m/s (positive for headwind, negative for tailwind)
   
     // launch angle in degrees

    double theta_max = 90; // maximum launch angle in degrees
    double theta_min = 0; // minimum launch angle in degrees
    const int angle_num = theta_max - theta_min + 1; // number of different launch angles to graph
    double angles[angle_num];

    // saving max positions for each angle
    double x_max_drag[angle_num];
    double x_max_tailwind[angle_num];
    double x_max_headwind[angle_num];

    // canvas for plotting
    //TCanvas *canvas_trajectory = new TCanvas("canvas_trajectory", "Trajectory", 300, 300);
    TCanvas *canvas_range = new TCanvas("canvas_range", "Range", 900, 300);
    canvas_range->Divide(3,1);
    int colors[] = {kRed, kBlue, kGreen+2, kMagenta, kCyan+1, kOrange+1, kViolet, kTeal+2, kPink+1, kGray+2, kAzure+2};

    
     for (int j = 0; j <= theta_max - theta_min; j++)
    {
        double theta_deg = theta_min + j; // launch angle in degrees
        angles[j] = theta_deg; // store the launch angle in degrees
        int color = colors[j % 11];

        //dependents
        double v_o = speed_mph * 0.44704; // meters per second
        double theta_rad = theta_deg * TMath::Pi() / 180; // launch angle in radians
        double v_x_o = v_o * cos(theta_rad); // initial x velocity
        double v_y_o = v_o * sin(theta_rad); // initial y velocity
        double v = v_o; // initial total velocity
        double b_2_m =0.0039+(0.0058/(1+exp((v-35)/5))); // drag coefficient for air resistance

     //velocities ---------------------------------------------------------------------

        // add the v for head/tail wind into velocity equations

        //variable C
        double v_y_drag[N]; // array to store the y velocities at each time step
        double v_x_drag[N]; // array to store the x velocities at each time step
        double v_drag[N]; // array to store the total velocities at each time step
        double B2M[N]; // array to store the drag coefficient at each time step
        v_y_drag[0] = v_y_o; // initialize the first y velocity
        v_x_drag[0] = v_x_o; // initialize the first x velocity
        v_drag[0] = v_o; // initialize the first total velocity
        B2M[0] = b_2_m; // initialize the first drag coefficient
        for (int i = 0; i < N-1; i++)
        {
            v = v_drag[i];

            v_x_drag[i+1] = v_x_drag[i] - (b_2_m)*v_x_drag[i]*v * dt; // update the x velocity using the differential form
            v_y_drag[i+1] = v_y_drag[i] + (g - (b_2_m)*v_y_drag[i]*v) * dt; // update the y velocity using the differential form
            v_drag[i+1] = sqrt(v_x_drag[i+1]*v_x_drag[i+1] + v_y_drag[i+1]*v_y_drag[i+1]); // update the total velocity
            B2M[i+1] = 0.0039+(0.0058/(1+exp((v-35)/5))); // update the drag coefficient
            // cout << "v_x_drag[" << i+1 << "] = " << v_x_drag[i+1] << ", v_y_drag[" << i+1 << "] = " << v_y_drag[i+1] << ", v_drag[" << i+1 << "] = " << v_drag[i+1] << endl;

        }

        double v_y_drag_tailwind[N]; // array to store the y velocities at each time step
        double v_x_drag_tailwind[N]; // array to store the x velocities at each time step
        double v_drag_tailwind[N]; // array to store the total velocities at each time step
        double B2M_tailwind[N]; // array to store the drag coefficient at each time step
        v_y_drag_tailwind[0] = v_y_o; // initialize the first y velocity
        v_x_drag_tailwind[0] = v_x_o; // initialize the first x velocity
        v_drag_tailwind[0] = v_o; // initialize the first total velocity
        B2M_tailwind[0] = b_2_m; // initialize the first drag coefficient
        for (int i = 0; i < N-1; i++)
        {
            v = v_drag_tailwind[i];

            v_x_drag_tailwind[i+1] = v_x_drag_tailwind[i] - (b_2_m)*v_x_drag_tailwind[i]*v * dt; // update the x velocity using the differential form
            v_y_drag_tailwind[i+1] = v_y_drag_tailwind[i] + (g - (b_2_m)*v_y_drag_tailwind[i]*v) * dt; // update the y velocity using the differential form
            v_drag_tailwind[i+1] = sqrt(v_x_drag_tailwind[i+1]*v_x_drag_tailwind[i+1] + v_y_drag_tailwind[i+1]*v_y_drag_tailwind[i+1]); // update the total velocity
            B2M_tailwind[i+1] = 0.0039+(0.0058/(1+exp((v-35)/5))); // update the drag coefficient
            // cout << "v_x_drag[" << i+1 << "] = " << v_x_drag[i+1] << ", v_y_drag[" << i+1 << "] = " << v_y_drag[i+1] << ", v_drag[" << i+1 << "] = " << v_drag[i+1] << endl;

        }

        double v_y_drag_headwind[N]; // array to store the y velocities at each time step
        double v_x_drag_headwind[N]; // array to store the x velocities at each time step
        double v_drag_headwind[N]; // array to store the total velocities at each time step
        double B2M_headwind[N]; // array to store the drag coefficient at each time step
        v_y_drag_headwind[0] = v_y_o; // initialize the first y velocity
        v_x_drag_headwind[0] = v_x_o; // initialize the first x velocity
        v_drag_headwind[0] = v_o; // initialize the first total velocity
        B2M_headwind[0] = b_2_m; // initialize the first drag coefficient
        for (int i = 0; i < N-1; i++)
        {
            v = v_drag_headwind[i];

            v_x_drag_headwind[i+1] = v_x_drag_headwind[i] - (b_2_m)*v_x_drag_headwind[i]*v * dt; // update the x velocity using the differential form
            v_y_drag_headwind[i+1] = v_y_drag_headwind[i] + (g - (b_2_m)*v_y_drag_headwind[i]*v) * dt; // update the y velocity using the differential form
            v_drag_headwind[i+1] = sqrt(v_x_drag_headwind[i+1]*v_x_drag_headwind[i+1] + v_y_drag_headwind[i+1]*v_y_drag_headwind[i+1]); // update the total velocity
            B2M_headwind[i+1] = 0.0039+(0.0058/(1+exp((v-35)/5))); // update the drag coefficient
            // cout << "v_x_drag[" << i+1 << "] = " << v_x_drag[i+1] << ", v_y_drag[" << i+1 << "] = " << v_y_drag[i+1] << ", v_drag[" << i+1 << "] = " << v_drag[i+1] << endl;

        }

        //constant C
        double v_y_drag_const[N]; // array to store the y velocities at each time step
        double v_x_drag_const[N]; // array to store the x velocities at each time step
        double v_drag_const[N]; // array to store the total velocities at each time step
        v_y_drag_const[0] = v_y_o; // initialize the first y velocity
        v_x_drag_const[0] = v_x_o; // initialize the first x velocity
        v_drag_const[0] = v_o; // initialize the first total velocity
        for (int i = 0; i < N-1; i++)
        {
            v_x_drag_const[i+1] = v_x_drag_const[i] - (B_2/m)*v_x_drag_const[i]*v_drag_const[i] * dt; // update the x velocity using the differential form
            v_y_drag_const[i+1] = v_y_drag_const[i] + (g - (B_2/m)*v_y_drag_const[i]*v_drag_const[i]) * dt; // update the y velocity using the differential form
            v_drag_const[i+1] = sqrt(v_x_drag_const[i+1]*v_x_drag_const[i+1] + v_y_drag_const[i+1]*v_y_drag_const[i+1]); // update the total velocity
            // cout << "v_x_drag[" << i+1 << "] = " << v_x_drag[i+1] << ", v_y_drag[" << i+1 << "] = " << v_y_drag[i+1] << ", v_drag[" << i+1 << "] = " << v_drag[i+1] << endl;

        }

     //positions -------------------------------------------------------

        // X&Y position (with drag)
        double y_drag[N];
        double x_drag[N];
        int count_1;
        y_drag[0] = y_o; // initialize the first y position with drag
        x_drag[0] = x_o; // initialize the first x position with drag
        for (int i = 0; i < N-1; i++)
        {
            y_drag[i+1] = y_drag[i] + v_y_drag[i] * dt; // update the y position using the differential form
            x_drag[i+1] = x_drag[i] + v_x_drag[i] * dt;
            count_1 = i+1;
            if (y_drag[i+1] < 0) { break; }
        }
        x_max_drag[j] = x_drag[count_1];
      

        double y_drag_tailwind[N];
        double x_drag_tailwind[N];
        int count_1_1;
        y_drag_tailwind[0] = y_o; // initialize the first y position with drag
        x_drag_tailwind[0] = x_o; // initialize the first x position with drag
        for (int i = 0; i < N-1; i++)
        {
            y_drag_tailwind[i+1] = y_drag_tailwind[i] + v_y_drag_tailwind[i] * dt; // update the y position using the differential form
            x_drag_tailwind[i+1] = x_drag_tailwind[i] + v_x_drag_tailwind[i] * dt;
            count_1_1 = i+1;
            if (y_drag_tailwind[i+1] < 0) { break; }
        }
        x_max_tailwind[j] = x_drag_tailwind[count_1_1];
       

        double y_drag_headwind[N];
        double x_drag_headwind[N];
        int count_1_2;
        y_drag_headwind[0] = y_o; // initialize the first y position with drag
        x_drag_headwind[0] = x_o; // initialize the first x position with drag
        for (int i = 0; i < N-1; i++)
        {
            y_drag_headwind[i+1] = y_drag_headwind[i] + v_y_drag_headwind[i] * dt; // update the y position using the differential form
            x_drag_headwind[i+1] = x_drag_headwind[i] + v_x_drag_headwind[i] * dt;
            count_1_2 = i+1;
            if (y_drag_headwind[i+1] < 0) { break; }
        }
        x_max_headwind[j] = x_drag_headwind[count_1_2];
    

        // graphing the results--------------------------------------------------------------------

        /* test plotting trajectory code 

        //  Plot x vs y
        canvas_trajectory->cd();

        TGraph *graph = new TGraph(count_1, x_drag, y_drag);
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
        */


    }

        TH2F *hist_x_max = new TH2F("hist_x_max", "Maximum x vs Launch Angle", angle_num, theta_min, theta_max, 1, 0, 200);
        TH2F *hist_x_max_tailwind = new TH2F("hist_x_max_tailwind", "Maximum x vs Launch Angle (Tailwind)", angle_num, theta_min, theta_max, 1, 0, 200);
        TH2F *hist_x_max_headwind = new TH2F("hist_x_max_headwind", "Maximum x vs Launch Angle (Headwind)", angle_num, theta_min, theta_max, 1, 0, 200);

        canvas_range->cd(1);
        TGraph *graph_drag = new TGraph(angle_num, angles, x_max_drag);

        graph_drag->SetMarkerColor(kBlack);
        hist_x_max->SetMarkerStyle(20);
        hist_x_max->SetMarkerSize(3);
        hist_x_max->GetXaxis()->SetTitle("Launch Angle (degrees)");
        hist_x_max->GetYaxis()->SetTitle("Maximum x (m)");
        hist_x_max->Draw("P");
        graph_drag-> Draw("same*");

        canvas_range->cd(2);
        TGraph *graph_tailwind = new TGraph(angle_num, angles, x_max_tailwind);
        graph_tailwind->SetMarkerColor(kBlue);
        hist_x_max_tailwind->SetMarkerStyle(20);
        hist_x_max_tailwind->SetMarkerSize(3);
        hist_x_max_tailwind->GetXaxis()->SetTitle("Launch Angle (degrees)");
        hist_x_max_tailwind->GetYaxis()->SetTitle("Maximum x (m)");
        hist_x_max_tailwind->Draw("P");
        graph_tailwind->Draw("same*");

        canvas_range->cd(3);
        TGraph *graph_headwind = new TGraph(angle_num, angles, x_max_headwind);
        graph_headwind->SetMarkerColor(kRed);
        hist_x_max_headwind->SetMarkerStyle(20);
        hist_x_max_headwind->SetMarkerSize(3);
        hist_x_max_headwind->GetXaxis()->SetTitle("Launch Angle (degrees)");
        hist_x_max_headwind->GetYaxis()->SetTitle("Maximum x (m)");
        hist_x_max_headwind->Draw("P");
        graph_headwind->Draw("same*");
}

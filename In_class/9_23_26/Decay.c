{
    const int N= 100;
    double dt = 0.01;
    double tau = 1.0;
    double t[N];
    double n[N];
    n[0] = 1000;
    t[0] = 0;
    double b = N*dt + t[0];

    for (int i; i < N-1; i++)
    {
        t[i+1] = t[i] + dt ; // or (i+1)*dt
        n[i+1] = n[i] - (n[i]/tau)*dt;
    }

    //graph n[i] vs t[i]

    TF1 * sol = new TF1("sol", "[0]*exp(-x/[1])", 0, b);
    sol->SetParameters(n[0], tau);
    
    TGraph *graph = new TGraph(N, t, n);
    graph->SetMarkerStyle(20);
    graph->SetMarkerColor(kBlue);
    graph->SetLineColor(kRed);
    graph->Draw("ALP");
    sol->Draw("SAME");
    graph->SetMarkerSize(1.5);

}
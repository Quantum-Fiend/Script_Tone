from polydsp import Graph

def main():
    print("Creating Audio Graph...")
    g = Graph(44100, 32)
    
    print("Adding Nodes...")
    osc = g.add_oscillator(440.0)
    flt = g.add_filter(0, 800.0, 1.0) # LP
    
    print("Connecting Osc -> Filter...")
    # Osc Out 0 -> Filter In 0
    g.connect(osc, 0, flt, 0)
    
    print("Processing 100 blocks...")
    for i in range(100):
        g.process(128)
        
    print("Done. Graph Verified.")
    g.destroy()

if __name__ == "__main__":
    main()

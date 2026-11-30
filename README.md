# Smart Disaster & Fire Emergency Routing System

A small C++ console project for practicing data structures and graph algorithms through a Rajshahi, Bangladesh sample emergency response map. It finds shortest routes, stores named locations in a custom hash table, and dispatches rescue requests by priority.

The project is intended for Visual Studio Community. Open `Smart Disaster & Fire Emergency Routing System.slnx` and run the console application from Visual Studio. Place names refer to real Rajshahi locations. The connections and distances are simplified sample data for demonstration, not live road, traffic, or emergency information.

## Features

- Custom adjacency-list graph, separate-chaining hash table, and max heap.
- Undirected weighted graph stored as adjacency lists.
- Brute-force shortest-path search that checks each simple route and keeps the lowest-distance route.
- Emergency request dispatch using a max heap. Priority 5 is handled before priority 1, and requests with equal priority are handled in arrival order.
- A menu-driven demonstration with 20 Rajshahi landmarks, campuses, transport hubs, and fire stations.

## Using the program

Choose **Find shortest route** and enter the exact location names shown by the program. Choose **Add rescue request** to enter a caller, incident location, and priority from 1 to 5. **Process highest-priority request** chooses the closest of the three represented fire stations on the sample graph and prints its shortest route. The road map option displays numbered locations and sample connections.

## Data structures and complexity

- The hash table uses separate chaining. Lookup, insertion, and removal are average O(1), and O(n) in the worst case.
- The graph uses adjacency lists. Brute-force routing checks every simple path, which can take exponential time as the map grows; the recursion uses O(V) path space.
- Heap insertion and removal take O(log n); reading the highest-priority item takes O(1).

## Development progress

- [x] Weighted graph and road map
- [x] Custom max heap for rescue priority
- [x] Custom hash table
- [x] Brute-force shortest-path search
- [x] Emergency routing integration

For larger maps, this project can be integrated with Dijkstra's algorithm for non-negative road distances to find shortest routes much faster.

## Location references

- [University of Rajshahi campus and city landmarks](https://www.ru.ac.bd/science/about-rajshahi/)
- [University of Rajshahi campus map](https://www.ru.ac.bd/wp-content/uploads/2022/09/RU-Map-2022.pdf)
- [Rajshahi Medical College Hospital](https://rmch.gov.bd/)
- [Rajshahi University of Engineering & Technology campus details](https://ete.ruet.ac.bd/page/campus-details)
- [Shah Makhdum Airport, Civil Aviation Authority of Bangladesh](https://new.caab.gov.bd/airports/rajshahi.html)
- [Bangladesh Fire Service and Civil Defence station information](https://fireservice.gov.bd/pages/static-pages/6922dcc6933eb65569e11fd1)
- [Varendra Research Museum, University of Rajshahi](https://www.ru.ac.bd/facilities/varendra-research-museum/)
- [Varendra University campus address](https://www.vu.edu.bd/at-a-glance)
- [District Judge Court, Rajshahi map links](https://rajshahi.judiciary.gov.bd/en/servicve-box-detail/court-location)
- [Bangladesh Bank Rajshahi Office address](https://www.bb.org.bd/pub/annual/auditfirpt/auditfinreport2026.pdf)

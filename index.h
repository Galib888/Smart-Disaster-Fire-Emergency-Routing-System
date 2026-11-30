#pragma once

#include <string>

inline const std::string index_html = R"HTML(<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <meta name="theme-color" content="#080d1a">
  <title>Smart Disaster &amp; Fire Emergency Routing System &middot; CAD Dashboard</title>
  <link rel="stylesheet" href="/app.css">
  <script src="/app.js" defer></script>
</head>
<body>
  <div class="app-layout">
    <!-- Sidebar Navigation -->
    <aside class="app-sidebar" id="app-sidebar">
      <div class="sidebar-header">
        <div class="brand-badge">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.3">
            <path d="M12 22s8-4 8-10V5l-8-3-8 3v7c0 6 8 10 8 10z"/>
          </svg>
        </div>
        <div class="brand-info">
          <strong>Rajshahi</strong>
          <small>Emergency Operations</small>
        </div>
      </div>

      <nav class="sidebar-nav" aria-label="System Navigation">
        <span class="nav-section-title">Navigation</span>
        
        <a class="nav-item active" data-tab="dashboard" role="button" tabindex="0">
          <div class="nav-icon">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <rect x="3" y="3" width="7" height="7"></rect>
              <rect x="14" y="3" width="7" height="7"></rect>
              <rect x="14" y="14" width="7" height="7"></rect>
              <rect x="3" y="14" width="7" height="7"></rect>
            </svg>
          </div>
          <span class="nav-label">Dashboard</span>
        </a>

        <a class="nav-item" data-tab="route" role="button" tabindex="0">
          <div class="nav-icon">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <polygon points="3 11 22 2 13 21 11 13 3 11"></polygon>
            </svg>
          </div>
          <span class="nav-label">Route Planner</span>
        </a>

        <a class="nav-item" data-tab="requests" role="button" tabindex="0">
          <div class="nav-icon">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M18 8A6 6 0 0 0 6 8c0 7-3 9-3 9h18s-3-2-3-9"></path>
              <path d="M13.73 21a2 2 0 0 1-3.46 0"></path>
            </svg>
          </div>
          <span class="nav-label">Emergency Requests</span>
          <span class="nav-badge" id="nav-requests-badge">0</span>
        </a>

        <a class="nav-item" data-tab="dispatch" role="button" tabindex="0">
          <div class="nav-icon">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <polygon points="13 2 3 14 12 14 11 22 21 10 12 10 13 2"></polygon>
            </svg>
          </div>
          <span class="nav-label">Dispatch Center</span>
        </a>

        <a class="nav-item" data-tab="topology" role="button" tabindex="0">
          <div class="nav-icon">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <circle cx="6" cy="6" r="3"></circle>
              <circle cx="18" cy="18" r="3"></circle>
              <line x1="8.5" y1="8.5" x2="15.5" y2="15.5"></line>
              <circle cx="6" cy="18" r="3"></circle>
              <line x1="6" y1="9" x2="6" y2="15"></line>
            </svg>
          </div>
          <span class="nav-label">Network Topology</span>
        </a>
      </nav>

      <div class="sidebar-footer">
        <div class="system-status-pill">
          <span class="status-dot"></span>
          <span id="connection-label">Connecting to server...</span>
        </div>
        <div class="sidebar-meta-row">
          <span>Backend</span>
          <span class="mono">C++ 127.0.0.1:8099</span>
        </div>
        <div class="sidebar-meta-row">
          <span>Environment</span>
          <span>Data Structures Lab</span>
        </div>
      </div>
    </aside>

    <!-- Main Content Area -->
    <div class="app-main">
      <!-- Top Header -->
      <header class="app-header">
        <div class="header-left">
          <button type="button" class="mobile-toggle" id="mobile-toggle" aria-label="Toggle Navigation">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" width="20" height="20">
              <line x1="3" y1="12" x2="21" y2="12"></line>
              <line x1="3" y1="6" x2="21" y2="6"></line>
              <line x1="3" y1="18" x2="21" y2="18"></line>
            </svg>
          </button>
          <div class="header-title-wrap">
            <div class="header-breadcrumb">
              <span>Operations Console</span>
              <span>/</span>
              <span class="active-crumb" id="current-tab-crumb">Dashboard</span>
            </div>
            <h1 id="current-tab-title">System Dashboard</h1>
          </div>
        </div>

        <div class="header-right">
          <div class="clock-pill">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <circle cx="12" cy="12" r="10"></circle>
              <polyline points="12 6 12 12 16 14"></polyline>
            </svg>
            <span id="live-clock">12:00:00 AM</span>
          </div>
          <span class="demo-tag">Academic Edition</span>
        </div>
      </header>

      <!-- Content Views (Tabs) -->
      <div class="content-body">
        
        <!-- =================================================================
             TAB 1: DASHBOARD
             ================================================================= -->
        <div class="tab-pane active" id="tab-dashboard">
          <div class="page-intro">
            <div class="page-intro-header">
              <div>
                <h2>Smart Disaster &amp; Emergency Routing System</h2>
                <p>
                  High-performance emergency command dashboard modeling Rajshahi city landmarks. Integrated C++ custom graph engine, separate-chaining hash table, and binary max-heap priority queue.
                </p>
              </div>
            </div>
          </div>

          <!-- KPI Metric Cards -->
          <section class="stats" aria-label="Network Summary Metrics">
            <article class="stat-card accent-locations">
              <div class="stat-header">
                <span class="stat-label">Mapped Locations</span>
                <div class="stat-icon">
                  <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                    <path d="M21 10c0 7-9 13-9 13s-9-6-9-13a9 9 0 0 1 18 0z"></path>
                    <circle cx="12" cy="10" r="3"></circle>
                  </svg>
                </div>
              </div>
              <strong class="stat-value" id="location-count">&mdash;</strong>
              <span class="stat-caption">Rajshahi vertices &amp; hubs</span>
            </article>

            <article class="stat-card accent-roads">
              <div class="stat-header">
                <span class="stat-label">Road Connections</span>
                <div class="stat-icon">
                  <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                    <circle cx="6" cy="6" r="3"></circle>
                    <circle cx="18" cy="18" r="3"></circle>
                    <line x1="8.5" y1="8.5" x2="15.5" y2="15.5"></line>
                    <line x1="6" y1="9" x2="6" y2="21"></line>
                  </svg>
                </div>
              </div>
              <strong class="stat-value" id="road-count">&mdash;</strong>
              <span class="stat-caption">Bidirectional graph edges</span>
            </article>

            <article class="stat-card accent-requests">
              <div class="stat-header">
                <span class="stat-label">Pending Rescues</span>
                <div class="stat-icon">
                  <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                    <path d="M10.29 3.86L1.82 18a2 2 0 0 0 1.71 3h16.94a2 2 0 0 0 1.71-3L13.71 3.86a2 2 0 0 0-3.42 0z"></path>
                    <line x1="12" y1="9" x2="12" y2="13"></line>
                    <line x1="12" y1="17" x2="12.01" y2="17"></line>
                  </svg>
                </div>
              </div>
              <strong class="stat-value" id="request-count">&mdash;</strong>
              <span class="stat-caption">Calls in Max-Heap queue</span>
            </article>

            <article class="stat-card accent-stations">
              <div class="stat-header">
                <span class="stat-label">Fire Stations</span>
                <div class="stat-icon">
                  <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                    <path d="M8.5 14.5A2.5 2.5 0 0 0 11 12c0-1.38-.5-2-1-3-1.072-2.143-.224-4.054 2-6 .5 2.5 2 4.9 4 6.5 2 1.6 3 3.5 3 5.5a7 7 0 1 1-14 0c0-1.153.433-2.294 1-3a2.5 2.5 0 0 0 2.5 2.5z"></path>
                  </svg>
                </div>
              </div>
              <strong class="stat-value">3</strong>
              <span class="stat-caption">Regional emergency bases</span>
            </article>
          </section>

          <!-- Split Dashboard Row: Data Structures Architecture & Live Activity -->
          <div class="card-grid-2">
            <!-- Left: Algorithmic Architecture -->
            <div class="panel">
              <div class="panel-header">
                <div class="panel-icon-wrap tech-icon-wrap">
                  <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                    <polyline points="16 18 22 12 16 6"></polyline>
                    <polyline points="8 6 2 12 8 18"></polyline>
                  </svg>
                </div>
                <div class="panel-title-group">
                  <p class="eyebrow">Academic Foundation</p>
                  <h3>Data Structures &amp; Algorithmic Core</h3>
                </div>
              </div>
              <p class="panel-desc">
                Custom low-level data structures implemented in C++ without standard library container overhead.
              </p>

              <div class="feature-list">
                <div class="feature-item">
                  <div class="feature-icon-badge" style="background:rgba(59,130,246,0.15);color:#60a5fa;">G</div>
                  <div>
                    <div class="feature-title">
                      <span>Adjacency-List Graph</span>
                      <span class="complexity-pill">O(V + E)</span>
                    </div>
                    <div class="feature-desc">Represents bidirectional road networks, edge distances, and city topology.</div>
                  </div>
                </div>

                <div class="feature-item">
                  <div class="feature-icon-badge" style="background:rgba(20,184,166,0.15);color:#2dd4bf;">H</div>
                  <div>
                    <div class="feature-title">
                      <span>Separate-Chaining Hash Table</span>
                      <span class="complexity-pill">Avg O(1)</span>
                    </div>
                    <div class="feature-desc">Fast O(1) landmark string-to-index resolution for incident coordinates.</div>
                  </div>
                </div>

                <div class="feature-item">
                  <div class="feature-icon-badge" style="background:rgba(245,158,11,0.15);color:#fbbf24;">M</div>
                  <div>
                    <div class="feature-title">
                      <span>Binary Max-Heap</span>
                      <span class="complexity-pill">O(log n)</span>
                    </div>
                    <div class="feature-desc">Dynamic priority queue prioritizing life-threatening Level 5 emergencies.</div>
                  </div>
                </div>

                <div class="feature-item">
                  <div class="feature-icon-badge" style="background:rgba(139,92,246,0.15);color:#c084fc;">P</div>
                  <div>
                    <div class="feature-title">
                      <span>Brute-Force Shortest Path</span>
                      <span class="complexity-pill">O(V!) / O(V) space</span>
                    </div>
                    <div class="feature-desc">Recursive backtracking visiting simple paths to determine optimal distance.</div>
                  </div>
                </div>
              </div>
            </div>

            <!-- Right: Real-time Activity Stream & Quick Launch -->
            <div class="panel">
              <div class="panel-header">
                <div class="panel-icon-wrap dispatch-icon-wrap">
                  <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                    <line x1="22" y1="12" x2="2" y2="12"></line>
                    <path d="M5.45 5.11L2 12v6a2 2 0 0 0 2 2h16a2 2 0 0 0 2-2v-6l-3.45-6.89A2 2 0 0 0 16.76 4H7.24a2 2 0 0 0-1.79 1.11z"></path>
                    <line x1="6" y1="16" x2="6.01" y2="16"></line>
                    <line x1="10" y1="16" x2="10.01" y2="16"></line>
                  </svg>
                </div>
                <div class="panel-title-group">
                  <p class="eyebrow">Session Stream</p>
                  <h3>Real-time Activity Feed</h3>
                </div>
              </div>
              <p class="panel-desc">
                Live chronological log of path computations, queued calls, and unit dispatches.
              </p>

              <div class="activity-feed-wrap" id="activity-feed">
                <div class="activity-item">
                  <div class="activity-badge system">
                    <svg width="12" height="12" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5"><polyline points="20 6 9 17 4 12"></polyline></svg>
                  </div>
                  <div class="activity-content">
                    <strong>System Initialized</strong> &middot; Connected to C++ backend at 127.0.0.1:8099
                  </div>
                  <div class="activity-time">Now</div>
                </div>
              </div>

              <div class="quick-actions-bar">
                <button type="button" class="btn btn-outline" onclick="switchTab('route')">
                  <span>Open Route Planner</span>
                  <span class="btn-icon">&rarr;</span>
                </button>
                <button type="button" class="btn btn-outline" onclick="switchTab('requests')">
                  <span>Log Rescue Call</span>
                  <span class="btn-icon">+</span>
                </button>
                <button type="button" class="btn btn-dispatch" onclick="switchTab('dispatch')">
                  <span>Go to Dispatch Center</span>
                  <span class="btn-icon">&rarr;</span>
                </button>
              </div>
            </div>
          </div>
        </div>

        <!-- =================================================================
             TAB 2: ROUTE PLANNER
             ================================================================= -->
        <div class="tab-pane" id="tab-route">
          <div class="page-intro">
            <h2>Point-to-Point Route Planner</h2>
            <p>
              Exhaustive shortest-path evaluation over the Rajshahi weighted road graph. Select any origin and destination to compare all simple routes and visualize the optimal path.
            </p>
          </div>

          <div class="card-grid-2">
            <!-- Left: Route Form -->
            <div class="panel">
              <div class="panel-header">
                <div class="panel-icon-wrap route-icon-wrap">
                  <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                    <polygon points="3 11 22 2 13 21 11 13 3 11"></polygon>
                  </svg>
                </div>
                <div class="panel-title-group">
                  <p class="eyebrow">Parameters</p>
                  <h3>Select Waypoint Coordinates</h3>
                </div>
              </div>
              <p class="panel-desc">
                Choose start and end locations. The backend C++ graph searches all paths recursively.
              </p>

              <form id="route-form" class="form-stack">
                <div class="form-group">
                  <label for="route-from">
                    <span>Starting Location (Origin)</span>
                    <span class="label-hint">Graph Source</span>
                  </label>
                  <div class="select-wrap">
                    <select id="route-from" required aria-label="Starting location"></select>
                  </div>
                </div>

                <div class="route-swap-row">
                  <button type="button" id="swap-route-btn" class="swap-btn" title="Swap origin and destination" aria-label="Swap origin and destination">
                    <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5">
                      <path d="M7 16V4m0 0L3 8m4-4l4 4m6 4v12m0 0l4-4m-4 4l-4-4"/>
                    </svg>
                  </button>
                </div>

                <div class="form-group">
                  <label for="route-to">
                    <span>Destination (Target)</span>
                    <span class="label-hint">Graph Target</span>
                  </label>
                  <div class="select-wrap">
                    <select id="route-to" required aria-label="Destination location"></select>
                  </div>
                </div>

                <button class="btn btn-primary" type="submit" id="route-submit-btn">
                  <span>Calculate Shortest Route</span>
                  <span class="btn-icon">
                    <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5">
                      <line x1="5" y1="12" x2="19" y2="12"></line>
                      <polyline points="12 5 19 12 12 19"></polyline>
                    </svg>
                  </span>
                </button>
              </form>
            </div>

            <!-- Right: Route Results -->
            <div class="panel">
              <div class="panel-header">
                <div class="panel-icon-wrap tech-icon-wrap">
                  <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                    <path d="M9 18l6-6-6-6"></path>
                  </svg>
                </div>
                <div class="panel-title-group">
                  <p class="eyebrow">Calculated Path</p>
                  <h3>Waypoint Journey Sequence</h3>
                </div>
              </div>
              <p class="panel-desc">
                Step-by-step traversal results with transit distance and intermediate nodes.
              </p>

              <div id="route-result" class="result-box empty-result">
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                  <circle cx="12" cy="12" r="10"></circle>
                  <line x1="12" y1="16" x2="12" y2="12"></line>
                  <line x1="12" y1="8" x2="12.01" y2="8"></line>
                </svg>
                <span>Select origin and destination and click Calculate.</span>
              </div>
            </div>
          </div>
        </div>

        <!-- =================================================================
             TAB 3: EMERGENCY REQUESTS
             ================================================================= -->
        <div class="tab-pane" id="tab-requests">
          <div class="page-intro">
            <h2>Emergency Incident Intake &amp; Triage</h2>
            <p>
              Submit incoming distress calls into the Max-Heap priority queue. Life-threatening Level 5 emergencies are automatically expedited to the top of the heap.
            </p>
          </div>

          <div class="card-grid-2">
            <!-- Left: Form -->
            <div class="panel">
              <div class="panel-header">
                <div class="panel-icon-wrap request-icon-wrap">
                  <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                    <path d="M18 8A6 6 0 0 0 6 8c0 7-3 9-3 9h18s-3-2-3-9"></path>
                    <path d="M13.73 21a2 2 0 0 1-3.46 0"></path>
                  </svg>
                </div>
                <div class="panel-title-group">
                  <p class="eyebrow">Call Intake</p>
                  <h3>Log Emergency Call</h3>
                </div>
              </div>
              <p class="panel-desc">
                Enter incident reporter and select location landmark.
              </p>

              <form id="request-form" class="form-stack">
                <div class="form-group">
                  <label for="caller-name">
                    <span>Caller Name / Organization</span>
                    <span class="label-hint">Max 80 chars</span>
                  </label>
                  <div class="input-with-icon">
                    <div class="input-icon">
                      <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                        <path d="M20 21v-2a4 4 0 0 0-4-4H8a4 4 0 0 0-4 4v2"></path>
                        <circle cx="12" cy="7" r="4"></circle>
                      </svg>
                    </div>
                    <input id="caller-name" type="text" maxlength="80" placeholder="e.g. Varendra University Security Office" required autocomplete="off">
                  </div>
                </div>

                <div class="form-group">
                  <label for="incident-location">
                    <span>Incident Location</span>
                    <span class="label-hint">Landmark Node</span>
                  </label>
                  <div class="select-wrap">
                    <select id="incident-location" required aria-label="Incident landmark"></select>
                  </div>
                </div>

                <div class="form-group">
                  <label for="incident-priority">
                    <span>Severity Priority</span>
                    <span class="label-hint">Max-Heap Key</span>
                  </label>
                  <div class="select-wrap">
                    <select id="incident-priority">
                      <option value="1">Level 1 &middot; Low (Minor advisory / Non-urgent)</option>
                      <option value="2">Level 2 &middot; Normal (Standard monitoring)</option>
                      <option value="3" selected>Level 3 &middot; Urgent (Immediate assistance)</option>
                      <option value="4">Level 4 &middot; High (Rapid containment required)</option>
                      <option value="5">Level 5 &middot; Critical (Major disaster / Fire alarm)</option>
                    </select>
                  </div>
                  <div class="priority-guide">
                    <div class="priority-chip" data-level="1" title="Priority 1: Low">1 &middot; Low</div>
                    <div class="priority-chip" data-level="2" title="Priority 2: Normal">2 &middot; Norm</div>
                    <div class="priority-chip active" data-level="3" title="Priority 3: Urgent">3 &middot; Urg</div>
                    <div class="priority-chip" data-level="4" title="Priority 4: High">4 &middot; High</div>
                    <div class="priority-chip" data-level="5" title="Priority 5: Critical">5 &middot; Crit</div>
                  </div>
                </div>

                <button class="btn btn-secondary" type="submit" id="request-submit-btn">
                  <span>Queue Emergency Request</span>
                  <span class="btn-icon">
                    <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5">
                      <line x1="12" y1="5" x2="12" y2="19"></line>
                      <line x1="5" y1="12" x2="19" y2="12"></line>
                    </svg>
                  </span>
                </button>
              </form>

              <div id="request-message" class="message" role="status"></div>
            </div>

            <!-- Right: Queue Logic Explanation -->
            <div class="panel">
              <div class="panel-header">
                <div class="panel-icon-wrap tech-icon-wrap">
                  <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                    <polygon points="12 2 2 7 12 12 22 7 12 2"></polygon>
                    <polyline points="2 17 12 22 22 17"></polyline>
                    <polyline points="2 12 12 17 22 12"></polyline>
                  </svg>
                </div>
                <div class="panel-title-group">
                  <p class="eyebrow">Priority Queue</p>
                  <h3>Max-Heap Ordering Principles</h3>
                </div>
              </div>
              <p class="panel-desc">
                How requests are sorted in memory to ensure optimal life-saving dispatch.
              </p>

              <div class="feature-list">
                <div class="feature-item">
                  <div class="feature-icon-badge" style="background:rgba(239,68,68,0.2);color:#f87171;">P5</div>
                  <div>
                    <div class="feature-title">Level 5 &middot; Critical Priority</div>
                    <div class="feature-desc">Structural fires, gas leaks, hospital code blues. Immediately floats to the root of the heap.</div>
                  </div>
                </div>

                <div class="feature-item">
                  <div class="feature-icon-badge" style="background:rgba(249,115,22,0.2);color:#fb923c;">P4</div>
                  <div>
                    <div class="feature-title">Level 4 &middot; High Priority</div>
                    <div class="feature-desc">Vehicular pileups, chemical hazards, transit terminal incidents.</div>
                  </div>
                </div>

                <div class="feature-item">
                  <div class="feature-icon-badge" style="background:rgba(245,158,11,0.2);color:#fde047;">P3</div>
                  <div>
                    <div class="feature-title">Level 3 &middot; Urgent Priority</div>
                    <div class="feature-desc">Localized electrical fault, campus alarm trigger. Dispatched before Levels 1 &amp; 2.</div>
                  </div>
                </div>

                <div class="feature-item">
                  <div class="feature-icon-badge" style="background:rgba(59,130,246,0.2);color:#93c5fd;">FIFO</div>
                  <div>
                    <div class="feature-title">Arrival Order Tie-Breaker</div>
                    <div class="feature-desc">When two calls share identical priority levels, the C++ heap compares arrival order (earlier calls dispatched first).</div>
                  </div>
                </div>
              </div>
            </div>
          </div>
        </div>

        <!-- =================================================================
             TAB 4: DISPATCH CENTER
             ================================================================= -->
        <div class="tab-pane" id="tab-dispatch">
          <div class="page-intro">
            <h2>Response Dispatch Operations Center</h2>
            <p>
              Inspect the root of the Max-Heap priority queue and dispatch the nearest fire station unit across the road network.
            </p>
          </div>

          <!-- Fire Stations Fleet Overview -->
          <div class="stations-overview">
            <div class="station-status-card">
              <div class="station-badge-icon">
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                  <path d="M12 22s8-4 8-10V5l-8-3-8 3v7c0 6 8 10 8 10z"/>
                </svg>
              </div>
              <div class="station-info">
                <strong>Rajshahi Fire Station</strong>
                <span>Dargapara &middot; Riverfront Zone (Station 0)</span>
              </div>
            </div>

            <div class="station-status-card">
              <div class="station-badge-icon">
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                  <path d="M12 22s8-4 8-10V5l-8-3-8 3v7c0 6 8 10 8 10z"/>
                </svg>
              </div>
              <div class="station-info">
                <strong>Rajshahi North Fire Station</strong>
                <span>Goalpara &middot; Airport Corridor (Station 1)</span>
              </div>
            </div>

            <div class="station-status-card">
              <div class="station-badge-icon">
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                  <path d="M12 22s8-4 8-10V5l-8-3-8 3v7c0 6 8 10 8 10z"/>
                </svg>
              </div>
              <div class="station-info">
                <strong>RU Campus Fire Station</strong>
                <span>Motihar &middot; University Zone (Station 2)</span>
              </div>
            </div>
          </div>

          <!-- Main Dispatch Console Card -->
          <div class="dispatch-action-card">
            <div class="panel-header">
              <div class="panel-icon-wrap dispatch-icon-wrap">
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                  <polygon points="13 2 3 14 12 14 11 22 21 10 12 10 13 2"></polygon>
                </svg>
              </div>
              <div class="panel-title-group">
                <p class="eyebrow">Tactical Unit Deployment</p>
                <h3>Deploy Optimal Emergency Unit</h3>
              </div>
            </div>
            <p class="panel-desc">
              Pops the highest-priority ticket from the Max-Heap, queries the graph for shortest path from all three fire stations, and assigns the closest available responder.
            </p>

            <button id="dispatch-button" class="btn btn-dispatch" type="button">
              <span>Dispatch Highest Priority Call</span>
              <span class="btn-icon">
                <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5">
                  <path d="M5 12h14"></path>
                  <path d="M12 5l7 7-7 7"></path>
                </svg>
              </span>
            </button>

            <div id="dispatch-result" class="dispatch-result">
              <span>Queue status: No dispatched incident. Click above to process next pending call.</span>
            </div>
          </div>
        </div>

        <!-- =================================================================
             TAB 5: NETWORK TOPOLOGY
             ================================================================= -->
        <div class="tab-pane" id="tab-topology">
          <div class="page-intro">
            <h2>Rajshahi Road Network Topology</h2>
            <p>
              Exploration of graph vertices and bidirectional road edges. Distances represent sample metrics used for algorithmic calculation.
            </p>
          </div>

          <div class="panel">
            <div class="roads-header-wrap">
              <div class="panel-header">
                <div class="panel-icon-wrap topology-icon-wrap">
                  <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                    <rect x="2" y="2" width="20" height="8" rx="2" ry="2"></rect>
                    <rect x="2" y="14" width="20" height="8" rx="2" ry="2"></rect>
                    <line x1="6" y1="6" x2="6.01" y2="6"></line>
                    <line x1="6" y1="18" x2="6.01" y2="18"></line>
                  </svg>
                </div>
                <div class="panel-title-group">
                  <p class="eyebrow">Adjacency List</p>
                  <h3>Road Segments &amp; Kilometers</h3>
                </div>
              </div>

              <div class="search-box">
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                  <circle cx="11" cy="11" r="8"></circle>
                  <line x1="21" y1="21" x2="16.65" y2="16.65"></line>
                </svg>
                <input type="text" id="road-search" placeholder="Filter road connections..." aria-label="Filter road connections">
              </div>
            </div>

            <div class="table-wrap">
              <table>
                <thead>
                  <tr>
                    <th scope="col">Origin Vertex (From)</th>
                    <th scope="col">Destination Vertex (To)</th>
                    <th scope="col">Sample Distance</th>
                  </tr>
                </thead>
                <tbody id="roads-table">
                  <tr>
                    <td colspan="3" class="table-empty">Loading road network connections...</td>
                  </tr>
                </tbody>
              </table>
            </div>
          </div>
        </div>

        <!-- Academic & Safety Disclaimer -->
        <div class="disclaimer">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
            <circle cx="12" cy="12" r="10"></circle>
            <line x1="12" y1="8" x2="12" y2="12"></line>
            <line x1="12" y1="16" x2="12.01" y2="16"></line>
          </svg>
          <span>
            <strong>University Project Demonstration:</strong> Data structures and graph algorithms developed for CSE Varendra University. Connections and distances are simplified sample data for demonstration, not live road, traffic, or emergency information.
          </span>
        </div>

      </div>

      <!-- App Footer -->
      <footer>
        <div class="footer-brand">
          SMART DISASTER &amp; FIRE EMERGENCY ROUTING SYSTEM
        </div>
        <div class="footer-meta">
          <span>CSE VU &middot; Data Structures Lab</span>
          <span>C++ High-Performance Server</span>
        </div>
      </footer>
    </div>
  </div>
</body>
</html>)HTML";

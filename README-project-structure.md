# Project structure

````
├── apps/
│   ├── api/                  # Backend service 
│   │   ├── src/
│   │   ├── Cargo.toml
│   │   └── Cargo.lock
│   │
│   ├── embedded/             # Embedded systems (For example code for railway, traffic light, etc.)
│   │   ├── railway-barrier/ 
│   │   │   ├── src/
│   │   │   └── ...
│   │   │
│   │   ├── traffic-lights/   
│   │   │   ├── src/
│   │   │   └── ...
│   │
│   └── web/                  # (Future) Monitoring dashboard
│       └── ...
│
│
├── docs/                    
│
├── docker-compose.yml      
└── README.md
````

# Smart Traffic Light T-Split – Unit Test Table

| Test ID | Test Name | What needs to be tested | Expected Result | Actual Result | Passed | Problems Found | Solution |
|---|---|---|---|---|---|---|---|
| UT-01 | No Traffic Situation | Check system behavior when no vehicles are detected | Pedestrian light turns green and all traffic lights stay red | Pedestrian light became green and all traffic lights stayed red | Yes | None | No action needed |
| UT-02 | North Traffic Detection | Detect a vehicle at the North traffic light | North traffic light turns green and all others stay red | North traffic light turned green correctly | Yes | None | No action needed |
| UT-03 | South Traffic Detection | Detect a vehicle at the South traffic light | South traffic light turns green and all others stay red | South traffic light turned green correctly | Yes | None | No action needed |
| UT-04 | West Traffic Detection | Detect a vehicle at the West traffic light | West traffic light turns green and all others stay red | West traffic light turned green correctly | Yes | None | No action needed |
| UT-05 | Traffic Priority Order | Verify the traffic light order when vehicles are waiting everywhere | North → South → Pedestrian → West | Correct traffic light sequence executed | Yes | Sequence timing was incorrect during first test | Delay timing adjusted |
| UT-06 | Multiple Vehicle Detection | Detect multiple waiting vehicles at the same time | System processes traffic lights in correct order | Vehicles processed in correct order | Yes | None | No action needed |
| UT-07 | Traffic Light Safety | Ensure no conflicting green lights appear | Only one direction green at a time | Only one green light active | Yes | Multiple LEDs activated during early testing | Corrected shift register logic |
| UT-08 | Sensor Stability | Stable detection while vehicle remains above sensor | Vehicle remains detected consistently | Small fluctuations detected | Partially | Sensor values fluctuated slightly | Added filtering and averaging |
| UT-09 | Sensor Failure Fallback | Check system behavior when all sensors stop working | System switches to a default pre-programmed traffic light program | System switched to fallback program correctly | Yes | Sensors returning invalid values caused unstable behavior during first test | Added sensor failure detection and fallback mode |

## Traffic System Logic

The smart traffic light system is designed for a T-split intersection. Ultrasonic sensors are placed in the ground and point upward to detect vehicles standing above them.

The system follows these rules:
- If there is no traffic, pedestrians receive a green light.
- If a vehicle is detected at North, South, or West, that direction receives green while all other directions remain red.
- When multiple vehicles are waiting, the system follows this order:
  1. North
  2. South
  3. Pedestrians
  4. West

## Final Conclusion

The tests showed that the smart traffic light system correctly detects vehicles and follows the programmed traffic light order. During testing, small sensor fluctuations and timing issues were discovered. After adjusting the timing and adding filtering, the system became more stable and reliable.
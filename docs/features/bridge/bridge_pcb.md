# PCB design

These images show the full bridge PCB flow from concept to manufacturable board: the schematic maps a modular I2C-based architecture around the MCP23017, PCA9685, and 74HC595 with dedicated headers for sensors, servos, buzzer, sonar, load cell (HX711), encoder, reed and IR inputs, while the routed PCB view shows a compact two-layer layout with clear +5V distribution, level-shifting near the bridge-module connector, protected power entry, and edge-oriented connectors for easier wiring; the top and bottom 3D renders confirm practical assembly spacing and footprint placement, including the central logic ICs, discrete passives, and peripheral connection points needed for a clean, serviceable bridge control node.

<p>
  <img src="../../assets/images/rocco/bridge-pcb_figure3_schematic.png" width="700"/>
</p>

<p>
  <img src="../../assets/images/rocco/bridge-pcb_figure4_pcb-design.png" width="700"/>
</p>

<p>
  <img src="../../assets/images/rocco/bridge-pcb_figure5_3D-model-top.png" width="700"/>
</p>

<p>
  <img src="../../assets/images/rocco/bridge-pcb_figure6_3D-model-bottom.png" width="700"/>
</p>
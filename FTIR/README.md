# FTIR (Frustrated Total Internal Reflection)

Frustrated total internal reflection is a phenomenon of light in a medium such as an acrylic or glass sheet that allows for the imaging of body contact with the surface. Briefly, FTIR occurs when light that is otherwise reflected internally within a medium is disrupted by the presence of an object close to or touching the medium. This allows the light to escape at the points of contact.

<img width="1244" height="343" alt="FTIR figure" src="https://github.com/user-attachments/assets/38117fc0-e5ce-4e2a-ad7f-a21ae67d2f8c" />



FTIR imaging allows for detection of gait or paw bearance abnormalities with higher fidelity than paw brightness alone. Furthermore, other forms of abnormal body contact (ie: abdomninal pressing) may be analyzed using FTIR.

Altering the base PixelPaws box to be compatible with FTIR imaging requires the use of a camera with a strobe output pin, an Arduino or other microprocessor, and some electronic components; however, the finished box will be capable of both FTIR and non-FTIR imaging. Furthermore, the materials for FTIR-capable boxes should be comparable in price with the base PixelPaws box.

## Parts list

| Part | Number Used | Notes |
| --- | --- | --- |
| Camera with strobe pin | 1 |
| Arduino Micro | 1 |
| 3A Fuse | 1 | 
| IRLZ44 MOSFET | 2 |
| 3 Position Rocker Switch | 1 |
| Barrel plug connectors | 2 |
| Acrylic Sheet | 1 | Sides polished -- See below |
| FTIR Imaging Box Top | 1 | 3D Print File Attached |
| 18-22 AWG Copper Wire | ~5 ft |
| Solder | 
| 850nm LED light strips | 120 cm | Same as Non-FTIR Box -- Just needs 40 more cm
| 12 V power supply with terminal connector | 1 | Same As Non-FTIR Box
| 3D printed box bottom with camera holder | 1 | Same As Non-FTIR Box





## Cameras for FTIR-capable imaging

In order to image near-simultaneous transluminated and FTIR video using a single camera, a camera assembly with a strobe pin output--powered when the camera captures imaging information--is used to temporally align lighting for FTIR and non-FTIR frames. Strobe-pin aligned lighting also allows for imaging at higher brightness without occurring extraneous heating, which may alter animal behavior.

Furthermore, a global shutter camera assembly is preferred, in order to produce frames with even lighting. However, this may not be necessary in correctly timed assemblies with a fast shutter speed.

The camera assembly used in the FTIR-capable box built in this the **Innomaker U20CAM-9281M**. This camera assembly includes a strobe pin, a global shutter, and is cable of recording framerates up to 120FPS, as well as being reasonably-priced and producing a usable quality video. 


## FTIR lighting and FTIR-capable surfaces

In order to produce total internal reflection, two sets of the identical LED strips used in bottom-up transluminescence imaging are placed perpendicular to the side of the acrylic or glass surface. These strips are wired to be separately powered and controlled from the transluminescence strips used for non-FTIR imaging.

The edges of the surface used in FTIR imaging must be relatively smooth, glossy, and transparent to light. Borosilicate float glass, which is cut to size by scoring, produces glossy surfaces ideal for light transmission. Furthermore, glass surfaces are more impervious to surface scratches. However, glass may be expensive, fragile, and somewhat of a sharps hazard.

Most clear acrylic, cut with saw blades, produce a dull and non-light transparent edge. However, we have found that it is relatively easy and quick to polish these edges to allow for light transfer for FTIR. First, the edges of acrylic must be sanded smooth with a high-grit sandpaper, such as using 200 grit followed by wet-sanding with a very high-grit (300+ grit) sandpaper. Following this, the edges are cleaned of any remaining acrylic dust, and two coats of a clear, high gloss nail polish are applied to produce a smooth, glossy edge. Using this method, any acrylic can be readily converted into an FTIR-capable surface.

A possible alternative is acrylic used for edgelit and sidelit signage, however this has not been tested.

## Arduino and circuit assembly for FTIR

<img width="1067" height="574" alt="Arduino_Lighting" src="https://github.com/user-attachments/assets/82bf2f59-06ed-4aeb-85a6-8e4a051743bb" />

As mentioned above, a circuit assembly uses the strobe signal from a camera chip to control the lights and temporally align alternating transluminated and FTIR frames. This also has the effect of only lighting the frames when the camera is collecting data, reducing LED power consumption and heat output, as well as making for more crisp, movement artifact-free images. 

As the voltage and amperage output from an Arduino is not sufficient to power light strips consistently, we instead use the Arduino to gate MOSFETs in order to drive rapid light switching. Furthermore, a 3-way switch is implemented, allowing the user to switch between alternating, constant, and no transillumination, which can be used to adjust camera settings. A circuit diagram of the control box can be found in this document.




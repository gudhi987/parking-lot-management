1. Entity modelling
- Parking Lot
    - Which is used to define components of parking lot, I mean how many floors does it have, floor mapping (What is contained within each floor, how many parking spots, what is the size of each parking spot, etc..) All the attributes that constitute the entire structur of the parking lot.
    - And also can have additonal metadata say unique_id, address, owner, contact details, etc.. If we might want to manage more parking lots as well.
    - It's core functionalities would be managing parking spots (I mean there might be issue at a parking spot so we need to mention that parking spot as not issuable at a given instant.), managing floors (what if by the time of registring the floors, a new floor is under maintainance and after few days it is also available, or there is need for maintainance for a particular floor and we need to stop parking spots from that floor)
- Parking Floor
    - A floor within a parking lot, which contains the details of parking spots available within a floor of a parking lot.
    - Typically it could have association with parking spots
    - The management of floor parking lots functionality is to be made available so that the parking lot can do the management.
- Parking Spot
    - A parking spot, what is the size of parking spot, what is allowed to park there? May be we can cost association as well based on the type of parking spot.
    - The management of parking spot functioality is to made availabe so that it can be managed, typically free, occupied, under_maintainance
- Vehicle
    - A vehicle that is wanted to be parked in the parking lot.
    - Typically, it can be a car (sedan, hatchbag, SUV, others..), bike or truck.
    - It's metadata can be number of the vehicle, type, etc.,
    - Association of vehicle to parking spot, independent of this class also need to be defined.
- Parking Ticket
    - Ticket that is provided when a parking spot is given to a vehicle owner.
    - It would contain metada like, ticket id, issued_at, issued_for (vehicle attribution)
- Entry Gate
    - Typically whenever a vehicle arrives at the gate, we need to be able to check if there is available paking slot for that vehicl type, and if it is available then issue a parking ticket.
- Exit Gate
    - When the user wants to exit, he will return the parking ticket, and we estimate the amount to be paid, provide a payment option and he can leave on successful payment.

2. PlantUML style UML diagram

![UML Diagram](../assets/mermaid-diagram.png)

3. Sequence Diagram

i. Entry Flow Sequence Diagram

![Sequence Diagram](../assets/entry-flow-sequence-diagram.png)

ii. Exit Flow Sequence Diagram

![Exit FLow Sequence Diagram](../assets/exit-flow-sequence-diagram.png)
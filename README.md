2D Physics Engine

A small header-only rigid body engine in C++ (namespace fisica). It simulates circles and rotating boxes.

Bodies

Each body has a position, velocity, angle and angular velocity, plus mass, restitution (bounce) and friction (default 0.5).

Mass 0 makes a body static (it never moves).
Inverse mass and inverse inertia are computed from the shape:
Circle: I = ½·m·r²
Box: I = m·(hx² + hy²) / 3 (hx, hy are the half-sizes)
Each step (avanzar(dt))
Integration (semi-implicit Euler), for every non-static body:
velocity += gravity · dt
position += velocity · dt
angle += angularVelocity · dt
Collisions, repeated 4 times per step, for every pair of bodies.
Collision detection
Circle – circle: distance between centers vs. sum of radii.
Box – box: SAT (separating axis theorem) on the 4 box axes. The contact points (up to 2) are found by clipping the incident edge against the reference box.
Circle – box: the circle is moved into the box's local frame and the closest point on the box is used.

Each contact gives a normal, a penetration depth and contact points.

Collision response
Normal impulse with restitution min(eA, eB), using the effective mass of linear and angular motion at each contact point.
Friction impulse along the tangent, limited by √(μA·μB) × normal impulse. It makes bodies slide, roll or spin.
Position correction: removes 80% of the penetration (ignoring the first 0.001) and splits it by inverse mass, so bodies don't sink into each other.
Errors

Invalid inputs (negative mass, non-positive size, bad dt, invalid ids) are written to LOGS.txt.

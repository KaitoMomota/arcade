#ifndef TRANSFORM_HPP_
#define TRANSFORM_HPP_

/**
 * @class Position
 * @details Wrap two integers X and Y as a class representing two coordinates in GridUnit in a 2d axis.
 */
class Position {
public:
    /**
     * Default constructor, sets x and y to 0
     */
    Position();
    /**
     * Base constructor, sets x and y to specified x and y
     */
    Position(double x, double y);
    /**
     * Copy constructor, sets x and y to the other position's x and y
     */
    Position(const Position &other);
    
    /**
     * Destructor.
     */
    ~Position() = default;
    
    /**
     * Sets current X value to x
     * @param x new value
     */
    void setX(double x);
    
    /**
     * Sets current Y value to y
     * @param y new value
     */
    void setY(double y);
    
    /**
     * Sets current X value to x and current Y value to y
     * @param x new X value
     * @param y new Y value
     * @see setX()
     * @see setY()
     */
    void setPosition(double x, double y);
    
    /**
     * Get current X value
     * @return X
     */
    double getX() const;
    
    /**
     * Get current Y value
     * @return Y
     */
    double getY() const;
    
    /**
     * Compares two positions and checks whether they have the same coordinates.
     * @param other the other position.
     * @return true if they are equal.
     */
    bool operator==(const Position &other);
    
    /**
     * Compares two positions and checks whether they don't have the same coordinates
     * @param other the other position
     * @return true if they are not equal.
     * @see operator==();
     */
    bool operator!=(const Position &other);
    
    /**
     * This function adds the X and Y coordinates of the provided position `other`
     * to the current position. It modifies the current position.
     * @param other The position to be added to the current position.
     * @return A reference to the current instance of the class with the updated X and Y coordinates.
     */
    Position &operator+=(const Position &other);
    
    /**
     * This function subtracts the X and Y coordinates of the current position
     * to the provided position `other`. It modifies the current position.
     * @param other The position to subtract from the current position.
     * @return A reference to the current instance of the class with the updated X and Y coordinates.
     */
    Position &operator-=(const Position &other);
    
    /**
     * This function adds the X and Y coordinates of the provided position `other`
     * to the current position and returns a new position.
     * The original position remains unchanged.
     * @param other The position to be added to the current position.
     * @return A new instance of the Position class with the updated X and Y coordinates.
     */
    Position operator+(const Position &other);
    
    
    /**
     * This function subtracts the X and Y coordinates of the current position
     * to the provided position `other` and returns a new position.
     * The original position remains unchanged.
     * @param other The position to subtract to the current position.
     * @return A new instance of the `Position` class with the updated X and Y coordinates
     */
    Position operator-(const Position &other);
    
    /**
     * This function copies the X and Y coordinates from the provided position `other`
     * to the current position. The current position is then updated.
     * @param other The position whose coordinates will be copied.
     */
    void operator=(const Position &other);
private:
    double _x = 0.0;
    double _y = 0.0;
};

typedef Position Size;

/**
 * @class Rotation
 * @details Wraps degrees and degrees operations
 */
class Rotation {
public:
    /**
     * Default constructor, set degrees to 0
     */
    Rotation();
    
    /**
     * Constructor, set internal degrees value to degrees
     */
    Rotation(double degrees);
    
    /**
     * Destructor.
     */
    ~Rotation() = default;
    
    /**
     * Set degrees value to {degrees % 360}
     * @param degrees
     */
    void setDegrees(double degrees);
    
    /**
     * Get current degrees value
     * @return degrees
     */
    double getDegrees() const;
    
    /**
     * This function adds to the degrees value the specified amount
     * to the current position. It modifies the current degrees value.
     * @param degrees The amount to add
     * @return A reference to the current instance of the class with the updated degrees.
     */
    Rotation &operator+=(double degrees);
    
    /**
     * This function subtract to the degrees value the specified amount
     * to the current position. It modifies the current degrees value.
     * @param degrees The amount to subtract
     * @return A reference to the current instance of the class with the updated degrees.
     */
    Rotation &operator-=(double degrees);
    
    /**
     * This function adds to the degrees value the specified amount
     * to the current position and returns a new Rotation
     * The original Rotation remains unchanged.
     * @param degrees The amount to add
     * @return A new instance of the `Rotation` class with the updated degrees.
     */
    Rotation operator+(double degrees);
    
    /**
     * This function subtract to the degrees value the specified amount
     * to the current position and returns a new Rotation
     * The original Rotation remains unchanged.
     * @param degrees The amount to subtract
     * @return A new instance of the `Rotation` class with the updated degrees.
     */
    Rotation operator-(double degrees);
    
    /**
     * This function returns the degrees value as a double
     * @return The stored degrees value.
     * @see getDegrees();
     */
    operator double () const;
    
    /**
     * This function sets the current degrees value to the newly specified degrees value.
     * @param degrees The amount to set
     * @see setDegrees();
     */
    void operator=(double degrees);
private:
    double _degrees = 0.0f;
};

/**
 * @class Transform
 * @details Wraps a Rotation, a Size, and a Position
 */
class Transform {
public:
    /**
     * Default constructor
     */
    Transform() = default;
    
    /**
     * Base constructor, sets position, rotation, and size to specified position rotation and size
     */
    Transform(const Position &position, const Rotation &rotation, const Size &size);
    
    /**
     * Base constructor, sets position, rotation, and size to specified position degrees and size
     */
    Transform(const Position &position, double degrees, const Size &size);
    
    /**
     * Deconstructor
     */
    ~Transform() = default;
    
    /**
     * Get current position
     * @return position
     */
    Position &getPosition();
    
    /**
     * Get current position as const
     * @return position
     */
    const Position &getPosition() const;
    
    /**
     * Get current size
     * @return size
     */  
    Size &getSize();
    
    /**
     * Get current size as const
     * @return size
     */
    const Size &getSize() const;
    
    /**
     * Get current rotation
     * @return rotation
     */
    Rotation &getRotation();
    
    /**
     * Get current rotation as const
     * @return rotation
     */
    const Rotation &getRotation() const;
private:
    Position _position = {};
    Rotation _rotation = {};
    Size _size = {};
};


#endif /* !TRANSFORM_HPP_ */

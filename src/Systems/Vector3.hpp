struct v3
{
    float x, y, z;

    void print()
    {
        std::cout << "X: " << x << ", Y: " << y << ", Z: " << z << std::endl;
    }

    float magnitude()
    {
        return sqrt(x*x + y*y + z*z);
    }

    void normalize()
    {
        float m = this->magnitude();

        if(m > 0)
        {
            if(x != 0) x /= m;
            if(y != 0) y /= m;
            if(z != 0) z /= m;
        }else
        {
            *this = {0, 0, 0};
        }
    }

    v3 normalized()
    {
        v3 a = *this;
        float m = a.magnitude();

        if(m > 0)
        {
            if(a.x != 0) a.x /= m;
            if(a.y != 0) a.y /= m;
            if(a.z != 0) a.z /= m;
        }else
        {
            a = {0, 0, 0};
        }

        return a;
    }

    static float dot(v3 a, v3 b)
    {
        return (a.x * b.x + a.y * b.y + a.z * b.z);
    }

    static v3 lerp(v3 a, v3 b, float t)
    {
        return {
            (a.x + (b.x - a.x) * t),
            (a.y + (b.y - a.y) * t),
            (a.z + (b.z - a.z) * t),
        };
    }
};

const v3 v3_zero = {0, 0, 0};
const v3 v3_one = {1, 1, 1};
const v3 v3_right = {1, 0, 0};
const v3 v3_up = {0, 0, 1};
const v3 v3_forward = {0, 1, 0};


v3 operator +(v3 a, v3 b)
{
    return {
        a.x + b.x,
        a.y + b.y,
        a.z + b.z
    };
}

v3 operator -(v3 a, v3 b)
{
    return {
        a.x - b.x,
        a.y - b.y,
        a.z - b.z
    };
}

v3 operator *(v3 a, v3 b)
{
    return {
        a.x * b.x,
        a.y * b.y,
        a.z * b.z
    };
}

v3 operator /(v3 a, v3 b)
{
    return {
        a.x / b.x,
        a.y / b.y,
        a.z / b.z
    };
}

v3 operator *(v3 a, float b)
{
    return {
        a.x * b,
        a.y * b,
        a.z * b
    };
}

v3 operator /(v3 a, float b)
{
    return {
        a.x / b,
        a.y / b,
        a.z / b
    };
}

v3 operator +=(v3& a, v3 b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;

    return a;
}

v3 operator -=(v3& a, v3 b)
{
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;

    return a;
}

v3 operator *=(v3& a, v3 b)
{
    a.x *= b.x;
    a.y *= b.y;
    a.z *= b.z;

    return a;
}

v3 operator /=(v3& a, v3 b)
{
    a.x /= b.x;
    a.y /= b.y;
    a.z /= b.z;

    return a;
}

v3 operator *=(v3& a, float b)
{
    a.x *= b;
    a.y *= b;
    a.z *= b;

    return a;
}

v3 operator /=(v3& a, float b)
{
    a.x /= b;
    a.y /= b;
    a.z /= b;

    return a;
}
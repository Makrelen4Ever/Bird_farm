struct v2 
{
    public:
        float x;
        float y;

        void print()
        {
            std::cout << "X: " << x << ", Y: " << y << std::endl;
        }

        void normalize()
        {
            float length = sqrt(x * x + y * y);
            x /= length;
            y /= length;
        }

        v2 normalized()
        {
            float length = sqrt(x * x + y * y);
            return {x / length, y / length};
        }

        v2 rotate(const float angle)
        {
            float rad = angle * DEG2RAD;
            float cosA = cosf(rad);
            float sinA = sinf(rad);

            return {
                x * cosA - y * sinA,
                x * sinA + y * cosA,
            };
        }

        float magnitude()
        {
            return sqrt(x * x + y * y);
        }

        static v2 lerp(v2 a, v2 b, float t)
        {
            return {
                (a.x + (b.x - a.x) * t),
                (a.y + (b.y - a.y) * t)
            };
        }

        static float distance(v2 a, v2 b)
        {
            return v2 {a.x - b.x, a.y - b.y}.magnitude();
        }

        static float dot(const v2 a, const v2 b)
        {
            return (a.x * b.x + a.y * b.y);
        }

        static float to_angle(const v2 v)
        {
            return atan2(v.y, v.x) * (57.29577951f) - 90;
        }

        static v2 from_angle(float angle)
        {
            return v2 {
                sinf(angle * DEG2RAD),
                cosf(angle * DEG2RAD)
            };
        }

        static v2 reflect(v2 dir, v2 nor)
        {
            return v2 {dir.x - 2 * (dir.x * nor.x) * nor.x, dir.y - 2 * (dir.y * nor.y) * nor.y};
        }
};

const v2 v2_zero = {0, 0};
const v2 v2_one = {1, 1};
const v2 v2_right = {1, 0};
const v2 v2_up = {0, 1};

v2 operator +(v2 a, v2 b)
{
    return {a.x + b.x, a.y + b.y};
}

v2 operator -(v2 a, v2 b)
{
    return {a.x - b.x, a.y - b.y};
}

v2 operator *(v2 a, v2 b)
{
    return {a.x * b.x, a.y * b.y};
}

v2 operator /(v2 a, v2 b)
{
    return {a.x / b.x, a.y / b.y};
}

v2 operator *(v2 v, float scaler)
{
    return {v.x * scaler, v.y * scaler};
}

v2 operator /(v2 v, float scaler)
{
    return {v.x / scaler, v.y / scaler};
}

v2 operator *(float scaler, v2 v)
{
    return {v.x * scaler, v.y * scaler};
}

v2 operator /(float scaler, v2 v)
{
    return {v.x / scaler, v.y / scaler};
}

v2 operator *=(v2& v, const float scaler)
{
    v.x *= scaler;
    v.y *= scaler;
    return v;
}

v2 operator /=(v2& v, const float scaler)
{
    v.x /= scaler;
    v.y /= scaler;
    return v;
}

v2 operator +=(v2& a, const v2 b)
{
    a.x += b.x;
    a.y += b.y;
    return a;
}

v2 operator -=(v2& a, const v2 b)
{
    a.x -= b.x;
    a.y -= b.y;
    return a;
}

v2 operator *=(v2& a, const v2 b)
{
    a.x *= b.x;
    a.y *= b.y;
    return a;
}

v2 operator /=(v2& a, const v2 b)
{
    a.x /= b.x;
    a.y /= b.y;
    return a;
}

bool AABB(v2 p1, v2 s1, v2 p2, v2 s2)
{
    return p1.x + s1.x > p2.x && p1.x < p2.x + s2.x && p1.y + s1.y > p2.y && p1.y < p2.y + s2.y;
}
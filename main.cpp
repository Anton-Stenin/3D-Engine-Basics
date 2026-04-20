
#define OLC_PGE_APPLICATION

#include "olcPixelGameEngine.h"
#include <vector>
#include <strstream>
#include <algorithm>

using namespace std;

struct vec3d {
    float x = 0;
    float y = 0;
    float z = 0;
    float w = 1;
    /*union {
        struct {
            float x, y, z;
        };
        struct {
            float pitch, yaw, roll;
        };
        float n[3] = {0, 0, 0};
    };
    
    vec3d() { x = y = z = 0; }
    
    vec3d(float a, float b, float c) {
        x = a;
        y = b;
        z = c;
    };
    
    float length() const {
        return sqrtf(x * x + y * y + z * z);
    }
    
    vec3d normal() { return *this / length(); }
    
    float dot(const vec3d &b) {
        return acosf((x * b.x + y * b.y + z * b.z) / (length() + b.length()));
    }
    
    vec3d cross(const vec3d &b) {
        return {n[1] * b.n[2] - n[2] * b.n[1],
                n[2] * b.n[0] - n[0] * b.n[2],
                n[0] * b.n[1] - n[1] * b.n[0]};
    }
    
    vec3d& operator+=(const vec3d& rhs) {
        this->x += rhs.x;
        this->y += rhs.y;
        this->z += rhs.z;
        return *this;
    }

    vec3d& operator-=(const vec3d& rhs) {
        this->x -= rhs.x;
        this->y -= rhs.y;
        this->z -= rhs.z;
        return *this;
    }

    vec3d& operator*=(const float rhs) {
        this->x *= rhs;
        this->y *= rhs;
        this->z *= rhs;
        return *this;
    }

    vec3d& operator/=(const float rhs) {
        this->x /= rhs;
        this->y /= rhs;
        this->z /= rhs;
        return *this;
    }
    
    vec3d operator+(const vec3d& rhs) const {
        vec3d r = {0,0,0};
        r.x = this->x + rhs.x;
        r.y = this->y + rhs.y;
        r.z = this->z + rhs.z;
        return r;
    }
    
    vec3d operator-(const vec3d& rhs) const {
        vec3d r = {0,0,0};
        r.x = this->x - rhs.x;
        r.y = this->y - rhs.y;
        r.z = this->z - rhs.z;
        return r;
    }
    
    vec3d operator*(const float rhs) const {
        vec3d r;
        r.x = this->x * rhs;
        r.y = this->y * rhs;
        r.z = this->z * rhs;
        return r;
    }
    
    vec3d operator/(const float rhs) const {
        vec3d r;
        r.x = this->x / rhs;
        r.y = this->y / rhs;
        r.z = this->z / rhs;
        return r;
    }*/
    
};

struct triangle {
    vec3d p[3];
    olc::Pixel pixel;
};

struct mesh {
    vector<triangle> triangles;
    
    bool LoadFromObjFile(const string sFileName) {
        ifstream f(sFileName);
        if (!f.is_open())
            return false;
        
        // Local cache of vertices
        vector<vec3d> verts;
        
        while (!f.eof()) {
            char line[128];
            f.getline(line, 128);
            
            strstream s;
            s << line;
            
            char junk;
            if (line[0] == 'v') {
                vec3d v;
                s >> junk >> v.x >> v.y >> v.z;
                verts.push_back(v);
            }
            if (line[0] == 'f') {
                int f[3];
                s >> junk >> f[0] >> f[1] >> f[2];
                triangles.push_back({verts[f[0] - 1], verts[f[1] - 1], verts[f[2] - 1]});
            }
        }
        return true;
    }
};

struct matrix4x4 {
    float m[4][4] = {0};
};

// Override base class with your custom functionality
class olcEngine3D : public olc::PixelGameEngine {

private:
/*
    float xAngle, zAngle;
*/
    mesh meshCube;
    matrix4x4 projectionMatrix;
    
    float fTheta;
    
    vec3d vCamera;
    
    /*
    matrix4x4 matRotZ, matRotX;
*/
    
    
    vec3d MatrixMultiplyVector(matrix4x4 &m, vec3d &i) {
        vec3d v;
        v.x = i.x * m.m[0][0] + i.y * m.m[1][0] + i.z * m.m[2][0] + i.w * m.m[3][0];
        v.y = i.x * m.m[0][1] + i.y * m.m[1][1] + i.z * m.m[2][1] + i.w * m.m[3][1];
        v.z = i.x * m.m[0][2] + i.y * m.m[1][2] + i.z * m.m[2][2] + i.w * m.m[3][2];
        v.w = i.x * m.m[0][3] + i.y * m.m[1][3] + i.z * m.m[2][3] + i.w * m.m[3][3];
        return v;
    }
    
    matrix4x4 Matrix_MakeIdentity() {
        matrix4x4 matrix;
        matrix.m[0][0] = 1.0f;
        matrix.m[1][1] = 1.0f;
        matrix.m[2][2] = 1.0f;
        matrix.m[3][3] = 1.0f;
        return matrix;
    }
    
    matrix4x4 Matrix_MakeRotationX(const float &fAngleRad) {
        matrix4x4 matrix;
        matrix.m[0][0] = 1;
        matrix.m[1][1] = cosf(fAngleRad * 0.5f);
        matrix.m[1][2] = sinf(fAngleRad * 0.5f);
        matrix.m[2][1] = -sinf(fAngleRad * 0.5f);
        matrix.m[2][2] = cosf(fAngleRad * 0.5f);
        matrix.m[3][3] = 1;
        return matrix;
    }
    
    matrix4x4 Matrix_MakeRotationY(float fAngleRad) {
        matrix4x4 matrix;
        matrix.m[0][0] = cosf(fAngleRad);
        matrix.m[0][2] = sinf(fAngleRad);
        matrix.m[2][0] = -sinf(fAngleRad);
        matrix.m[1][1] = 1.0f;
        matrix.m[2][2] = cosf(fAngleRad);
        matrix.m[3][3] = 1.0f;
        return matrix;
    }
    
    matrix4x4 Matrix_MakeRotationZ(const float &fAngleRad) {
        matrix4x4 matrix;
        matrix.m[0][0] = cosf(fAngleRad);
        matrix.m[0][1] = sinf(fAngleRad);
        matrix.m[1][0] = -sinf(fAngleRad);
        matrix.m[1][1] = cos(fAngleRad);
        matrix.m[2][2] = 1.0f;
        matrix.m[3][3] = 1.0f;
        return matrix;
    }
    
    matrix4x4 Matrix_MakeTranslation(float x, float y, float z) {
        matrix4x4 matrix;
        matrix.m[0][0] = 1.0f;
        matrix.m[1][1] = 1.0f;
        matrix.m[2][2] = 1.0f;
        matrix.m[3][3] = 1.0f;
        matrix.m[3][0] = x;
        matrix.m[3][1] = y;
        matrix.m[3][2] = z;
        return matrix;
    }
    
    matrix4x4 Matrix_MakeProjection(float fFovDegrees, float fAspectRatio, float fNear, float fFar) {
        matrix4x4 matrix;
        float fFovRad = 1.0f / tanf(fFovDegrees * 0.5f / 180.0f * 3.14159f);
        matrix.m[0][0] = fAspectRatio * fFovRad;
        matrix.m[1][1] = fFovRad;
        matrix.m[2][2] = fFar / (fFar - fNear);
        matrix.m[3][2] = (-fFar * fNear) / (fFar - fNear);
        matrix.m[2][3] = 1.0f;
        matrix.m[3][3] = 0.0f;
        return matrix;
    }
    
    matrix4x4 Matrix_MultiplyMatrix(matrix4x4 &m1, matrix4x4 &m2) {
        matrix4x4 matrix;
        for (int c = 0; c < 4; c++)
            for (int r = 0; r < 4; r++)
                matrix.m[r][c] = m1.m[r][0] * m2.m[0][c] + m1.m[r][1] * m2.m[1][c] +
                                 m1.m[r][2] * m2.m[2][c] + m1.m[r][3] * m2.m[3][c];
        return matrix;
    }
    
    
    vec3d Vector_Add(vec3d &v1, vec3d &v2) {
        return {v1.x + v2.x, v1.y + v2.y, v1.z + v2.z};
    }
    
    vec3d Vector_Sub(vec3d &v1, vec3d &v2) {
        return {v1.x - v2.x, v1.y - v2.y, v1.z - v2.z};
    }
    
    vec3d Vector_Mul(vec3d &v, float k) {
        return {v.x * k, v.y * k, v.z * k};
    }
    
    vec3d Vector_Div(vec3d &v, float k) {
        return {v.x / k, v.y / k, v.z / k};
    }
    
    float Vector_DotProduct(vec3d &v1, vec3d &v2) {
        return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
    }
    
    float Vector_Length(vec3d &v) {
        return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    }
    
    vec3d Vector_Normalize(vec3d &v) {
        float l = Vector_Length(v);
        return {v.x / l, v.y / l, v.z / l};
    }
    
    vec3d Vector_CrossProduct(vec3d &v1, vec3d &v2) {
        vec3d r;
        r.x = v1.y * v2.z - v1.z * v2.y;
        r.y = v1.z * v2.x - v1.x * v2.z;
        r.z = v1.x * v2.y - v1.y * v2.x;
        return r;
    }
    
    
    // Taken From Command Line Webcam Video
    olc::Pixel GetColour(float lum) {
        olc::Pixel result;
        int pixel_bw = (int) (17.0f * lum);
        switch (pixel_bw) {
            case 0:
                result = olc::BLACK; // BLACK(0, 0, 0)
                break;
            case 1:
                result = olc::Pixel(16, 16, 16);
                break;
            case 2:
                result = olc::Pixel(32, 32, 32);
                break;
            case 3:
                result = olc::Pixel(48, 48, 48);
                break;
            case 4:
                result = olc::VERY_DARK_GREY; // VERY_DARK_GREY(64, 64, 64)
                break;
            case 5:
                result = olc::Pixel(80, 80, 80);
                break;
            case 6:
                result = olc::Pixel(96, 96, 96);
                break;
            case 7:
                result = olc::Pixel(112, 112, 112);
                break;
            case 8:
                result = olc::DARK_GREY; // DARK_GREY(128, 128, 128)
                break;
            case 9:
                result = olc::Pixel(144, 144, 144);
                break;
            case 10:
                result = olc::Pixel(160, 160, 160);
                break;
            case 11:
                result = olc::Pixel(176, 176, 176);
                break;
            case 12:
                result = olc::GREY; // GREY(192, 192, 192)
                break;
            case 13:
                result = olc::Pixel(208, 208, 208);
                break;
            case 14:
                result = olc::Pixel(224, 224, 224);
                break;
            case 15:
                result = olc::Pixel(240, 240, 240);
                break;
            case 16:
                result = olc::WHITE; // WHITE(255, 255, 255)
                break;
            default:
                result = olc::BLACK;
        }
        return result;
    }


public:
    olcEngine3D() {
        // Name your application
        sAppName = "3D Cube";
    }

public:
    bool OnUserCreate() override {
        meshCube.LoadFromObjFile("teapot.obj");
        projectionMatrix = Matrix_MakeProjection(90.0f, (float) ScreenHeight() / (float) ScreenWidth(), 0.1f, 1000.0f);
        
        return true;
    }
    
    bool OnUserUpdate(float fElapsedTime) override {
        FillRect(0, 0, ScreenWidth(), ScreenHeight(), olc::BLACK);
        
        // Set up rotation matrices
        matrix4x4 matRotZ, matRotX;
        fTheta += 1.0f * fElapsedTime;
        
        matRotZ = Matrix_MakeRotationZ(fTheta * 0.5f);
        matRotX = Matrix_MakeRotationX(fTheta);
        
        // приблизить / отодвинуть
        matrix4x4 matTrans;
        matTrans = Matrix_MakeTranslation(0.0f, 0.0f, 8.0f);
        
        
        matrix4x4 matWorld;
        matWorld = Matrix_MakeIdentity();
        matWorld = Matrix_MultiplyMatrix(matRotZ, matRotX);
        matWorld = Matrix_MultiplyMatrix(matWorld, matTrans);
        
        // solve z-depth problem
        vector<triangle> vecTrianglesToRaster;
        
        // Draw triangles
        for (auto tri : meshCube.triangles) {
            triangle triProjected, triTransformed;
            
            triTransformed.p[0] = MatrixMultiplyVector(matWorld, tri.p[0]);
            triTransformed.p[1] = MatrixMultiplyVector(matWorld, tri.p[1]);
            triTransformed.p[2] = MatrixMultiplyVector(matWorld, tri.p[2]);
            
            // Calculate a triangle normal
            vec3d normal, line1, line2;
            
            line1 = Vector_Sub(triTransformed.p[1], triTransformed.p[0]);
            line2 = Vector_Sub(triTransformed.p[2], triTransformed.p[0]);
            normal = Vector_CrossProduct(line1, line2);
            normal = Vector_Normalize(normal);
            
            // нам нужно понять, насколько похож вектор нормали треугольникана вектор, идущий из глаза наблюдателя
            // к этому треугольника. Это можно сделать через скалярное (покомпонентное) произведение. Если оно > 0 -
            // угол между векторами <90 градусов, то есть, если спроецировать один вектор на другой, то получится не
            // нулевая проекция. В отличие от случая перпендикулярных векторов (проекция в точку) или разнонаправленных
            // векторов (проекции нет), для которых скалярное произведение < 0;
            
            // Get ray from triangle to the camera
            vec3d vCameraRay = Vector_Sub(triTransformed.p[0], vCamera);
            
            // If a ray is aligned with the normal, then the triangle is visible
            if (Vector_DotProduct(normal, vCameraRay) < 0.0f) {
                
                // illumination
                vec3d light_direction = {0.0f, 0.0f, -1.0f};
                light_direction = Vector_Normalize(light_direction);
                
                // How "aligned" are light direction with a triangle surface normal ?
                float dp =
//                        max(0.1f,
                               Vector_DotProduct(light_direction, normal)
//                               )
                               ;
                
                olc::Pixel pixel = GetColour(dp);
                triTransformed.pixel = pixel;
                
                // Project triangles 3D -> 2D
                triProjected.p[0] = MatrixMultiplyVector(projectionMatrix, triTransformed.p[0]);
                triProjected.p[1] = MatrixMultiplyVector(projectionMatrix, triTransformed.p[1]);
                triProjected.p[2] = MatrixMultiplyVector(projectionMatrix, triTransformed.p[2]);
                triProjected.pixel = triTransformed.pixel;
                
                triProjected.p[0] = Vector_Div(triProjected.p[0], triProjected.p[0].w);
                triProjected.p[1] = Vector_Div(triProjected.p[1], triProjected.p[1].w);
                triProjected.p[2] = Vector_Div(triProjected.p[2], triProjected.p[2].w);
    
                // Scale to view
                // from -1 <-> 1 to 0 <-> 2
                vec3d vOffsetView = {1, 1, 0};
                triProjected.p[0] = Vector_Add(triProjected.p[0], vOffsetView);
                triProjected.p[1] = Vector_Add(triProjected.p[1], vOffsetView);
                triProjected.p[2] = Vector_Add(triProjected.p[2], vOffsetView);
                
                // from 0 <-> 2 to 0 <-> 1 and then from 0 <-> 1 to 0 <-> ScreenWidth
                triProjected.p[0].x *= 0.5f * (float) ScreenWidth();
                triProjected.p[0].y *= 0.5f * (float) ScreenHeight();
                triProjected.p[1].x *= 0.5f * (float) ScreenWidth();
                triProjected.p[1].y *= 0.5f * (float) ScreenHeight();
                triProjected.p[2].x *= 0.5f * (float) ScreenWidth();
                triProjected.p[2].y *= 0.5f * (float) ScreenHeight();
                
                vecTrianglesToRaster.push_back(triProjected);
                
            }
        }
        
        // Sort triangles from back to front, so the ones that are closer to us
        // get drawn upon those, that are further away. This is a temporary solution for the z-buffer problem
        sort(vecTrianglesToRaster.begin(), vecTrianglesToRaster.end(),
             [](triangle &t1, triangle &t2) {
                 // sort by mid point z values of the triangles
                 float z1 = (t1.p[0].z + t1.p[1].z + t1.p[2].z) / 3.0f;
                 float z2 = (t2.p[0].z + t2.p[1].z + t2.p[2].z) / 3.0f;
                 return z1 > z2;
             });
        
        for (auto &triProjected: vecTrianglesToRaster) {
            // Rasterize triangle
            FillTriangle(triProjected.p[0].x, triProjected.p[0].y,
                         triProjected.p[1].x, triProjected.p[1].y,
                         triProjected.p[2].x, triProjected.p[2].y,
                         triProjected.pixel
            );
            /*DrawTriangle(triProjected.p[0].x, triProjected.p[0].y,
                         triProjected.p[1].x, triProjected.p[1].y,
                         triProjected.p[2].x, triProjected.p[2].y,
                         olc::BLACK
            );*/
        }
        
        return true;
    }
};

int main() {
    olcEngine3D engine;
    if (engine.Construct(512, 360, 2, 2))
        engine.Start();
    
    return 0;
}

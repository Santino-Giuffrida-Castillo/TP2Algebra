#include "raylib.h"
#include <iostream>
#include <cmath>
using namespace std;

Vector3 sumVectors(Vector3 firstVector, Vector3 secondVector)
{
    return { firstVector.x + secondVector.x,
             firstVector.y + secondVector.y,
             firstVector.z + secondVector.z };
}

Vector3 scaleVector(Vector3 vector, float scale)
{
    return { vector.x * scale, vector.y * scale, vector.z * scale };
}
//pitagoras
float getMagnitude(Vector3 vector) 
{
    return sqrt(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
}
//si a este resultado lo divido por el producto de las magnitudes de los dos vectores y despues le hago el arccoseno me tira el angulo
float dotProduct(Vector3 firstVector, Vector3 secondVector)
{
    return firstVector.x * secondVector.x +
        firstVector.y * secondVector.y +
        firstVector.z * secondVector.z;
}

Vector3 crossProduct(Vector3 firstVector, Vector3 secondVector)
{
    return { firstVector.y * secondVector.z - firstVector.z * secondVector.y,
             firstVector.z * secondVector.x - firstVector.x * secondVector.z,
             firstVector.x * secondVector.y - firstVector.y * secondVector.x };
}

// Rotates a vector around the X axis, then Y, then Z (angles in degrees)
Vector3 rotateVector(Vector3 vector, float angleX, float angleY, float angleZ) 
{
    // los pasamos a radianes para hacer seno y coseno
    float radiansX = angleX * DEG2RAD;
    float radiansY = angleY * DEG2RAD;
    float radiansZ = angleZ * DEG2RAD;

    //el cos(0) = 1 y el del seno es 0, 

    Vector3 rotatedX = 
    {
        vector.x,
        vector.y * cos(radiansX) - vector.z * sin(radiansX), //rotamos en y angleX y le restamos en z porque pasa a mirar para ese lado 
        vector.y * sin(radiansX) + vector.z * cos(radiansX) // como arranca a mirar para z la nueva z va a ser ese cuanto miro para z + la otra z vieja 
    };

    Vector3 rotatedXY = 
    {
        rotatedX.x * cos(radiansY) + rotatedX.z * sin(radiansY),// aca lo mismo que arriva
        rotatedX.y,
        -rotatedX.x * sin(radiansY) + rotatedX.z * cos(radiansY)// es negativo por el sentido en el que lo rotamos
    };

    Vector3 rotatedXYZ = 
    {
        rotatedXY.x * cos(radiansZ) - rotatedXY.y * sin(radiansZ),
        rotatedXY.x * sin(radiansZ) + rotatedXY.y * cos(radiansZ),
        rotatedXY.z
    };

    return rotatedXYZ;
}
//Es para sacar el cuadrado de la piramie en el que esta actualmente
int GetStepIndex(int level, int stepCount) 
{
    //si es negativo lo devolvemos asi no mas
    if (level <= 0)
    {
        return 0;
    }
    //guarda el total de indices, osea desde que sube hasta que baja  ej (12321, en total son 5)
    int mirrorCycle = 2 * (stepCount - 1);
    //es el indice que esta parado actualmente
    int stepIndex = level % mirrorCycle;

    //Pregunto si el indice se fue de la cantidad de escalones por ej, 1 2 3 2 1 si es mayor a 3 se tiene que reiniciar 
    if (stepIndex > stepCount - 1)
    {
        stepIndex = mirrorCycle - stepIndex;
    }

    return stepIndex;
}

void drawFace(Vector3 corner1, Vector3 corner2, Vector3 corner3, Vector3 corner4, Color color) 
{
    // lo hacemos al reves para que se puedan ver de los 2 lados 
    DrawTriangle3D(corner1, corner2, corner3, color);
    DrawTriangle3D(corner3, corner2, corner1, color);
    DrawTriangle3D(corner1, corner3, corner4, color);
    DrawTriangle3D(corner4, corner3, corner1, color);

    //dibujamos el contorno
    DrawLine3D(corner1, corner2, BLACK);
    DrawLine3D(corner2, corner3, BLACK);
    DrawLine3D(corner3, corner4, BLACK);
    DrawLine3D(corner4, corner1, BLACK);
}

//aca sacamos las esquinas
Vector3 getCorner(Vector3 center, Vector3 halfWidth, Vector3 halfDepth, Vector3 halfHeight, int widthSign, int depthSign, int heightSign)
{
    // vamos sumando la mitad de cada eje y asi sacamos la esquina, porque arrancamos desde el medio
    Vector3 corner = sumVectors(center, scaleVector(halfWidth, widthSign));
    corner = sumVectors(corner, scaleVector(halfDepth, depthSign));
    corner = sumVectors(corner, scaleVector(halfHeight, heightSign));
    return corner;
}
// aca con la funcion de arriva dibujamos las caras 
void drawStep(Vector3 center, Vector3 halfWidth, Vector3 halfDepth, Vector3 halfHeight)
{
    //primero sacamos las esquinas de abajo
    Vector3 bottom1 = getCorner(center, halfWidth, halfDepth, halfHeight, -1, -1, -1);
    Vector3 bottom2 = getCorner(center, halfWidth, halfDepth, halfHeight, 1, -1, -1);
    Vector3 bottom3 = getCorner(center, halfWidth, halfDepth, halfHeight, 1, 1, -1);
    Vector3 bottom4 = getCorner(center, halfWidth, halfDepth, halfHeight, -1, 1, -1);
    //despues las de arriva 
    Vector3 top1 = getCorner(center, halfWidth, halfDepth, halfHeight, -1, -1, 1);
    Vector3 top2 = getCorner(center, halfWidth, halfDepth, halfHeight, 1, -1, 1);
    Vector3 top3 = getCorner(center, halfWidth, halfDepth, halfHeight, 1, 1, 1);
    Vector3 top4 = getCorner(center, halfWidth, halfDepth, halfHeight, -1, 1, 1);

    drawFace(bottom1, bottom2, bottom3, bottom4, RED);
    drawFace(top1, top2, top3, top4, BLUE);
    drawFace(bottom1, bottom2, top2, top1, GOLD);
    drawFace(bottom2, bottom3, top3, top2, ORANGE);
    drawFace(bottom3, bottom4, top4, top3, GOLD);
    drawFace(bottom4, bottom1, top1, top4, ORANGE);
}


void updateOrbitCamera(Camera3D& camera, float& horizontalAngle, float& verticalAngle, float& distance) 
{
    const float rotationSpeed = 0.3f;   
    const float zoomSpeed = 0.1f;       

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) 
    {
        Vector2 mouseMovement = GetMouseDelta();
        horizontalAngle -= mouseMovement.x * rotationSpeed;
        verticalAngle += mouseMovement.y * rotationSpeed;
    }
    // para que se mantenga mirando al cuadrado 

    if (verticalAngle > 89)
    {
        verticalAngle = 89;
    }
    if (verticalAngle < -89)
    {
        verticalAngle = -89;
    }

    distance -= GetMouseWheelMove() * distance * zoomSpeed;

    //aca tambien limitamos la distancia para que no se acerque y tampoco aleje tanto
    if (distance < 2)
    {
        distance = 2;
    }
    if (distance > 500)
    {
        distance = 500;
    }


    float horizontalRadians = horizontalAngle * DEG2RAD;
    float verticalRadians = verticalAngle * DEG2RAD;

    camera.position.x = distance * cos(verticalRadians) * sin(horizontalRadians);
    camera.position.y = distance * sin(verticalRadians);
    camera.position.z = distance * cos(verticalRadians) * cos(horizontalRadians);
}

// ---------- Input ----------
int askNumber(const char* variableName) 
{
    int number = 0;
    cout << "Ingresa el " << variableName << " (1 a 10): ";
    cin >> number;
    while (number < 1 || number > 10) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Valor incorrecto. Ingresa el " << variableName << " (1 a 10): ";
        cin >> number;
    }
    return number;
}

int main() 
{

    int stepCount = askNumber("N");      
    int mirrorCount = askNumber("M");   

    InitWindow(1000, 700, "TP_2");
    SetTargetFPS(60);
    float totalPerimeter = 0;
    float totalArea = 0;
    float totalVolume = 0;
    // lo vamos a usar para el area y perimetro
    float previousSideLength = 0;

    float randomLength = GetRandomValue(20, 60) / 10.0f;
    float rotationX = GetRandomValue(0, 359);
    float rotationY = GetRandomValue(0, 359);
    float rotationZ = GetRandomValue(0, 359);


    Vector3 vectorA = rotateVector({ randomLength, 0, 0 }, rotationX, rotationY, rotationZ);
    Vector3 vectorB = rotateVector({ 0, 0, -randomLength }, rotationX, rotationY, rotationZ);
    float baseSideLength = getMagnitude(vectorA);

    Vector3 normalAB = crossProduct(vectorA, vectorB);
    // sacamos el vector C del producto cruz de A y B y el largo como pidio la consigna  1/N * magnitud del vector A.
    Vector3 vectorC = scaleVector(normalAB, 1.0f / (stepCount * baseSideLength));

    float stepHeight = getMagnitude(vectorC);


    int lowestLevel = 0;
    //La cantidad de repeticiones contando la primera  * los escalones sacando el ultimo
    int highestLevel = (mirrorCount + 1) * (stepCount - 1);
    int totalSteps = highestLevel - lowestLevel + 1;



    for (int i = lowestLevel; i <= highestLevel; i++)
    {
        //sacamos el indice del escalon actual
        int stepIndex = GetStepIndex(i, stepCount);
        //sacamos el lado del cuadrado que vamos a hacer (proporcional a la cantidad de cuadrados que ya lleva)
        float sideLength = baseSideLength * (stepCount - stepIndex) / stepCount;

        //calculamos el area visible total, que es el lado al cuadrado (porque es un cuadrado visto desde arriva) menos el del anterior y nos da lo que queda visible
        totalArea += fabs(sideLength * sideLength - previousSideLength * previousSideLength);
        // suma los 2 perimetros 
        totalPerimeter += 4 * sideLength + 4 * previousSideLength;

        //estos son los laterales 
        totalArea += 4 * sideLength * stepHeight;
        totalPerimeter += 4 * (2 * sideLength + 2 * stepHeight);
        //Volumen = area de la base (lado*lado) * altura
        totalVolume += sideLength * sideLength * stepHeight;

        previousSideLength = sideLength;
    }
    //agregamos la cara superior del ultimo cuadrado
    totalArea += previousSideLength * previousSideLength;
    totalPerimeter += 4 * previousSideLength;


    cout << "\nVector A = (" << vectorA.x << ", " << vectorA.y << ", " << vectorA.z << ")  magnitude: " << baseSideLength << endl;
    cout << "Vector B = (" << vectorB.x << ", " << vectorB.y << ", " << vectorB.z << ")  magnitude: " << getMagnitude(vectorB) << endl;
    cout << "Vector C = (" << vectorC.x << ", " << vectorC.y << ", " << vectorC.z << ")  magnitude: " << stepHeight << endl;
    cout << "Rotation: X " << rotationX << "  Y " << rotationY << "  Z " << rotationZ << endl;
    cout << "Dot products (0 means 90 degrees): A.B = " << dotProduct(vectorA, vectorB) << "  A.C = " << dotProduct(vectorA, vectorC) << "  B.C = " << dotProduct(vectorB, vectorC) << endl;
    cout << "\nTotal steps: " << totalSteps << endl;
    cout << "Sum of face perimeters: " << totalPerimeter << endl;
    cout << "Sum of face areas: " << totalArea << endl;
    cout << "Volume: " << totalVolume << endl;

    float cameraHorizontalAngle = 45;
    float cameraVerticalAngle = 25;
    //Ponemos la camara masomenos lejos para que se pueda ver la figura
    float cameraDistance = totalSteps * stepHeight * 1.5f + baseSideLength * 3;

    //inicializamos la camara 
    Camera3D camera = { 0 };
    camera.target = { 0, 0, 0 };
    camera.up = { 0, 1, 0 };
    camera.fovy = 45;
    camera.projection = CAMERA_PERSPECTIVE;

    //para centrar la figura
    float middleLevel = (highestLevel + 1) / 2.0f;

    while (!WindowShouldClose())
    {
        updateOrbitCamera(camera, cameraHorizontalAngle, cameraVerticalAngle, cameraDistance);

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(camera);

        for (int level = lowestLevel; level <= highestLevel; level++) 
        {
            int stepIndex = GetStepIndex(level, stepCount);
            //la proporcion del  tamanio original
            float sizeRatio = (float)(stepCount - stepIndex) / stepCount;
            // le sumamos 0.5f para ir a la mitad del escalon
            Vector3 stepCenter = scaleVector(vectorC, level + 0.5f - middleLevel);
            Vector3 halfWidth = scaleVector(vectorA, sizeRatio / 2);
            Vector3 halfDepth = scaleVector(vectorB, sizeRatio / 2);
            Vector3 halfHeight = scaleVector(vectorC, 0.5f);
   

            drawStep(stepCenter, halfWidth, halfDepth, halfHeight);
        }

        EndMode3D();

        DrawText(TextFormat("N = %d   M = %d", stepCount, mirrorCount), 10, 10, 20, BLACK);
        DrawText(TextFormat("Sum of face perimeters: %.2f", totalPerimeter), 10, 40, 20, BLACK);
        DrawText(TextFormat("Sum of face areas: %.2f", totalArea), 10, 70, 20, BLACK);
        DrawText(TextFormat("Volume: %.2f", totalVolume), 10, 100, 20, BLACK);
        DrawText("Drag with left click to rotate - Mouse wheel to zoom", 10, 670, 20, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
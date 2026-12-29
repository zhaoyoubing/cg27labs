
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

glm::mat4 getChildBranchTransform(
    const glm::mat4& parentTransform, 
    float attachHeight,       // Distance along parent branch (e.g., parentLength)
    float phyllotaxisDeg,     // Roll angle around trunk (e.g., index * 137.5f)
    float branchingAngleDeg   // Pitch angle outward from trunk (e.g., 35.0f)
) {
    // 1. Start at parent's position and orientation
    glm::mat4 transform = parentTransform;

    // 2. Move up the parent branch to the spawn point
    transform = glm::translate(transform, glm::vec3(0.0f, attachHeight, 0.0f));

    // 3. Phyllotaxis: Roll around local Y (growth axis) FIRST
    transform = glm::rotate(transform, glm::radians(phyllotaxisDeg), glm::vec3(0.0f, 1.0f, 0.0f));

    // 4. Branching Angle: Pitch outward around local X SECOND
    transform = glm::rotate(transform, glm::radians(branchingAngleDeg), glm::vec3(1.0f, 0.0f, 0.0f));

    return transform;
}

/*
glm::quat getChildOrientation(
    const glm::quat& parentOrientation,
    float phyllotaxisDeg,
    float branchingAngleDeg
) {
    // Roll around local Y
    glm::quat roll = glm::angleAxis(glm::radians(phyllotaxisDeg), glm::vec3(0.0f, 1.0f, 0.0f));
    
    // Pitch around local X
    glm::quat pitch = glm::angleAxis(glm::radians(branchingAngleDeg), glm::vec3(1.0f, 0.0f, 0.0f));

    // Combine: Parent -> Roll -> Pitch
    return parentOrientation * roll * pitch;
}
*/

glm::mat4 getLeafTransform(
    const glm::mat4& twigTransform,
    float attachHeight,
    float phyllotaxisDeg,
    float divergenceDeg,
    float skyAlignStrength, // 0.0 = strictly follow branch, 1.0 = face straight up
    float randomTwistDeg,
    float droopDeg
) {
    // 1. Move along twig & apply phyllotaxis + divergence
    glm::mat4 mat = glm::translate(twigTransform, glm::vec3(0.0f, attachHeight, 0.0f));
    mat = glm::rotate(mat, glm::radians(phyllotaxisDeg), glm::vec3(0.0f, 1.0f, 0.0f));
    mat = glm::rotate(mat, glm::radians(divergenceDeg),  glm::vec3(1.0f, 0.0f, 0.0f));

    // 2. Heliotropism: Twist leaf around its stem (+Y) so its face (+Z) points toward World +Y
    glm::vec3 leafPos = glm::vec3(mat[3]);
    glm::vec3 leafDir = glm::normalize(glm::vec3(mat[1])); // Local +Y in world space
    glm::vec3 rawNormal = glm::normalize(glm::vec3(mat[2])); // Local +Z in world space
    glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f);

    // Avoid gimbal singularity if leaf points straight up/down
    if (glm::abs(glm::dot(leafDir, worldUp)) < 0.99f) {
        glm::vec3 right = glm::normalize(glm::cross(leafDir, worldUp));
        glm::vec3 skyNormal = glm::cross(right, leafDir);

        // Blend raw normal with sky-facing normal
        glm::vec3 finalNormal = glm::normalize(glm::mix(rawNormal, skyNormal, skyAlignStrength));
        glm::vec3 finalRight = glm::normalize(glm::cross(leafDir, finalNormal));

        // Rebuild rotation basis (X = right, Y = leafDir, Z = finalNormal)
        mat[0] = glm::vec4(finalRight, 0.0f);
        mat[1] = glm::vec4(leafDir,    0.0f);
        mat[2] = glm::vec4(finalNormal, 0.0f);
        mat[3] = glm::vec4(leafPos,    1.0f);
    }

    // 3. Apply organic variation (twist around stem, droop downward)
    mat = glm::rotate(mat, glm::radians(randomTwistDeg), glm::vec3(0.0f, 1.0f, 0.0f));
    mat = glm::rotate(mat, glm::radians(droopDeg),       glm::vec3(1.0f, 0.0f, 0.0f));

    return mat;
}
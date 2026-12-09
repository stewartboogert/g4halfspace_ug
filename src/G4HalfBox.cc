#include "G4HalfBox.hh"

G4HalfBox::G4HalfBox() {}

G4double G4HalfBox::ImplicitFunction(const G4ThreeVector &p) const {
    return 0;
};

std::vector<G4ThreeVector> G4HalfBox::RayIntersection(const G4ThreeVector &p, const G4ThreeVector &v) const {
    return std::vector<G4ThreeVector>();
}

G4double G4HalfBox::DistanceToSurface(const G4ThreeVector &p) const {
    return 0;
};

G4double G4HalfBox::DistanceToSurface(const G4ThreeVector &p, const G4ThreeVector &v) const {
    return 0;
};

void G4HalfBox::GetExtent(G4ThreeVector& maxBounds, G4ThreeVector& minBounds, const G4ThreeVector& boundLimit) const {
}

G4ThreeVector G4HalfBox::SurfaceNormal(const G4ThreeVector &p) const {
    return G4ThreeVector();
};

G4ThreeVector G4HalfBox::ClosestSurfacePoint(const G4ThreeVector &p) const {
    return G4ThreeVector();
};

void G4HalfBox::Transform(const G4AffineTransform& t) {
    return;
};

G4HalfSurface* G4HalfBox::CopyTransform(const G4AffineTransform& t) const {
    return new G4HalfBox();
}


std::ostream& G4HalfBox::StreamInfo(std::ostream& ostr) const {
    return ostr;
};

G4SurfaceMeshCGAL* G4HalfBox::GetSurfaceMesh() {
    return new G4SurfaceMeshCGAL();
};
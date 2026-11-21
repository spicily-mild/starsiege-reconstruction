{
   TMat3F t1;
   TMat3F rm;
   TMat3F base;
   if (mode == 1)
   {
      if (part69c)
      {
         base = xform6a0;
         xform = part69c->xf94;
         Point3F v = part69c->vel194;
         float t = manager->getCurrentTime() - part69c->t308;
         v.x = t * v.x;
         v.y = t * v.y;
         v.z = t * v.z;
         xform.p += v;
      }
      else
      {
         SimObject *cam = manager->findObject("orbitCamera");
         if (cam)
         {
            vehicleAttachCamera(cam, this);
            Console->evaluate("focusCamera(\"orbitCamera\");");
            sub_4053d4(cam);
         }
         return;
      }
   }
   else
   {
      int i = nodeIndex;
      ShapeNode *n = obj594->nodes[i];
      sub_61ac10(n);
      base = *(TMat3F *)n->mat;
   }
   rm.set(*(EulerF *)&aimVec, eyePos);
   m_mul(rm, base, &t1);
   m_mul(t1, xform, &xform2);
   xform2.normalize();
}